#pragma once

#include <atomic>
#include <csignal>
#include <cstdint>
#include <filesystem>
#include <semaphore>
#include <stdexcept>
#include <string>

#include <toml++/toml.hpp>

namespace chrysanthemum {

class Application {
 public:
  void launch(int argc, char** argv) const;

 private:
  void http(const toml::table& config, uint16_t port) const;
  void rpc(const toml::table& config, uint16_t port) const;
  void create_user_by_email(const toml::table& config, const std::string& email,
                            const std::string& name,
                            const std::string& password) const;
  void set_password_for_email_user(const toml::table& config,
                                   const std::string& email,
                                   const std::string& password) const;
  void list_user(const toml::table& config) const;
  void add_role_for_user(const toml::table& config, const std::string& user,
                         const std::string& role) const;
  void remove_role_from_user(const toml::table& config, const std::string& user,
                             const std::string& role) const;

  inline static const std::string RABBITMQ = "rabbitmq";
  inline static const std::string REDIS = "redis";
  inline static const std::string COOKIE_KEY = "cookie-key";
  inline static const std::string SEAWEEDFS = "seaweedfs";
  inline static const std::string OPENSEARCH = "openserch";
  inline static const std::string HYDRANGEA = "hydrangea";
  inline static const std::string WEBHOOK = "webhook";
};
}  // namespace chrysanthemum
