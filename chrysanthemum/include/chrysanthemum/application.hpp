#pragma once

#include <cstdint>
#include <filesystem>
#include <string>

namespace chrysanthemum {
class Application {
 public:
  void launch(int argc, char** argv) const;

 private:
  void http(const std::filesystem::path& config_file, uint16_t port) const;
  void rpc(const std::filesystem::path& config_file, uint16_t port) const;
  void create_user_by_email(const std::filesystem::path& config_file,
                            const std::string& email, const std::string& name,
                            const std::string& password) const;
  void set_password_for_email_user(const std::filesystem::path& config_file,
                                   const std::string& email,
                                   const std::string& password) const;
  void list_user(const std::filesystem::path& config_file) const;
  void add_role_for_user(const std::filesystem::path& config_file,
                         const std::string& user,
                         const std::string& role) const;
  void remove_role_from_user(const std::filesystem::path& config_file,
                             const std::string& user,
                             const std::string& role) const;
};
}  // namespace chrysanthemum
