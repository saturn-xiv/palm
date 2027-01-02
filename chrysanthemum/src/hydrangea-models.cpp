#include "chrysanthemum/hydrangea.hpp"

#include <boost/json.hpp>

std::expected<void, std::string> chrysanthemum::hydrangea::dao::job::finish(
    pqxx::work& tx, const std::string& sn,
    const std::chrono::time_point<std::chrono::system_clock>& launched_at,
    const std::chrono::nanoseconds& elapsed, int32_t status_code,
    const std::string& stdout, const std::string& stderr) {
  pqxx::result res = tx.exec(
      R"SQL(UPDATE hydrangea_job_logs SET launched_at=$1::timestamp, elapsed=$2, status_code=$3, stdout=$4, stderr=$5, updated_at=CURRENT_TIMESTAMP WHERE id = $6)SQL",
      pqxx::params{camellia::iso8601(launched_at), elapsed.count(), status_code,
                   stdout, stderr, sn});
  if (res.affected_rows() != 1) {
    const std::string err = std::format("failed to set result for job {}", sn);
    return std::unexpected(err);
  }
  return {};
}

inline static std::string to_json(const std::vector<std::string>& args) {
  boost::json::value jv = boost::json::value_from(args);
  return boost::json::serialize(jv);
}

void chrysanthemum::hydrangea::dao::job::create(
    pqxx::work& tx, const std::string& sn, const std::string& ip,
    const std::string& name, const std::string& version,
    const std::string& summary, const std::vector<std::string>& args,
    const std::string& script) {
  tx.exec(
        R"SQL(INSERT INTO hydrangea_job_logs(sn, ip, name, version, summary, args, script, updated_at) VALUES($1, $2, $3, $4, $5::jsonb, $6, CURRENT_TIMESTAMP))SQL",
        pqxx::params{sn, ip, name, version, summary, to_json(args), script})
      .no_rows();
}

void chrysanthemum::hydrangea::dao::job::create(
    pqxx::work& tx, uint32_t user, const std::string& sn, const std::string& ip,
    const std::string& name, const std::string& version,
    const std::string& summary, const std::vector<std::string>& args,
    const std::string& script) {
  tx.exec(
        R"SQL(INSERT INTO hydrangea_job_logs(user_id, sn, ip, name, version, summary, args, script, updated_at) VALUES($1, $2, $3, $4, $5::jsonb, $6, CURRENT_TIMESTAMP))SQL",
        pqxx::params{user, sn, ip, name, version, summary, to_json(args),
                     script})
      .no_rows();
}
