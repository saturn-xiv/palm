#pragma once

#include <cstdint>

#include <hydrangea.grpc.pb.h>
#include <camellia/camellia.hpp>

namespace chrysanthemum {
namespace hydrangea {
namespace dao {
namespace job {
void create(pqxx::work& tx, const std::string& sn, const std::string& ip,
            const std::string& name, const std::string& version,
            const std::string& summary, const std::vector<std::string>& args,
            const std::string& script);
void create(pqxx::work& tx, uint32_t user, const std::string& sn,
            const std::string& ip, const std::string& name,
            const std::string& version, const std::string& summary,
            const std::vector<std::string>& args, const std::string& script);
std::expected<void, std::string> finish(
    pqxx::work& tx, const std::string& sn,
    const std::chrono::time_point<std::chrono::system_clock>& launched_at,
    const std::chrono::nanoseconds& elapsed, int32_t status_code,
    const std::string& stdout, const std::string& stderr);

}  // namespace job

}  // namespace dao

class Webhook {
 public:
  struct Job {
    Job(const toml::table& config);

    std::string version;
    std::string summary;
    std::string secret;
    std::string script;
  };
  Webhook(std::shared_ptr<camellia::postgresql::Pool> db,
          const toml::table& config);

  int github(const toml::table& rabbitmq, const std::string& id,
             const httplib::Request& request) const;
  int gogs(const toml::table& rabbitmq, const std::string& id,
           const httplib::Request& request) const;

  template <typename T>
  int execute(const toml::table& rabbitmq_config, const std::string& ip,
              const std::string& name, const T& header,
              const std::string& body) const {
    auto job = this->_jobs.find(name);
    if (job == this->_jobs.end()) {
      spdlog::warn("couldn't found job {}", name);
      return httplib::StatusCode::NotFound_404;
    }
    if (!header.verify(job->second.secret, body)) {
      spdlog::error("invalid sign");
      return httplib::StatusCode::Forbidden_403;
    }

    nlohmann::json data = {{"id", name},
                           {"version", job->second.version},
                           {"header", header},
                           {"payload", nlohmann::json::parse(body)}};
    inja::Environment env;
    spdlog::debug("load job from {}", job->second.script);
    const auto script = env.render_file(job->second.script, data);
    palm::hydrangea::v1::Task task;
    task.set_sn(camellia::uuid());
    task.set_name(name);
    task.set_summary(job->second.summary);
    task.set_version(job->second.version);
    task.set_script(script);

    {
      auto cx = this->_db->acquire();
      pqxx::work tx(cx.get());
      chrysanthemum::hydrangea::dao::job::create(tx, task.sn(), ip, task.name(),
                                                 task.version(), task.summary(),
                                                 {}, task.script());

      tx.commit();
    }

    auto rabbitmq = camellia::rabbitmq::Client::open(rabbitmq_config);
    if (!rabbitmq) {
      spdlog::error("{}", rabbitmq.error());
      return httplib::StatusCode::InternalServerError_500;
    }
    {
      auto res = rabbitmq->publish(
          "",
          boost::typeindex::type_id_with_cvr<palm::hydrangea::v1::Task>()
              .pretty_name(),
          camellia::uuid(),
          {boost::typeindex::type_id_with_cvr<palm::portal::v1::EmailTask>()
               .pretty_name()},
          task);
      if (!res) {
        spdlog::error("{}", res.error());
        return httplib::StatusCode::InternalServerError_500;
      }
    }
    return httplib::StatusCode::OK_200;
  }

 private:
  std::string _working_dir;
  std::set<std::string> _cc;
  std::set<std::string> _bcc;
  std::map<std::string, Job> _jobs;
  std::shared_ptr<camellia::postgresql::Pool> _db;
};

class StashService final : public palm::hydrangea::v1::StashService::Service {
 public:
 private:
};

class JobService final : public palm::hydrangea::v1::JobService::Service {
 public:
  JobService(std::shared_ptr<camellia::postgresql::Pool> db) : _db(db) {}
  grpc::Status Report(grpc::ServerContext* context,
                      const palm::hydrangea::v1::JobReportRequest* request,
                      google::protobuf::Empty* reply) override;

 private:
  std::shared_ptr<camellia::postgresql::Pool> _db;
};

}  // namespace hydrangea
}  // namespace chrysanthemum
