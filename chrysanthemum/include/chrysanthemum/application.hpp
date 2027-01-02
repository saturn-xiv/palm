#pragma once

#include <camellia/camellia.hpp>

namespace chrysanthemum {

class Application {
 public:
  int launch(int argc, char** argv) const;

 private:
  int http(const toml::table& config, uint16_t port) const;
  int rpc(const toml::table& config, uint16_t port) const;
  int create_user_by_email(const toml::table& config, const std::string& email,
                           const std::string& name,
                           const std::string& password) const;
  int set_password_for_email_user(const toml::table& config,
                                  const std::string& email,
                                  const std::string& password) const;
  int list_user(const toml::table& config) const;
  int add_role_for_user(const toml::table& config, const std::string& user,
                        const std::string& role) const;
  int remove_role_from_user(const toml::table& config, const std::string& user,
                            const std::string& role) const;

  std::expected<std::shared_ptr<camellia::postgresql::Pool>, std::string>
  open_postgresql(const toml::table& config) const;
  std::expected<void, std::string> init_rabbitmq(
      const toml::table& config) const;

  inline static const std::string RABBITMQ = "rabbitmq";
  inline static const std::string REDIS = "redis";
  inline static const std::string COOKIE_KEY = "cookie-key";
  inline static const std::string SEAWEEDFS = "seaweedfs";
  inline static const std::string OPENSEARCH = "openserch";
  inline static const std::string HYDRANGEA = "hydrangea";
  inline static const std::string WEBHOOK = "webhook";
};
}  // namespace chrysanthemum
