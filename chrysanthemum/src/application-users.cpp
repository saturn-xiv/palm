#include "chrysanthemum/application.hpp"
#include "chrysanthemum/portal.hpp"

void chrysanthemum::Application::create_user_by_email(
    const std::filesystem::path& config_file, const std::string& name,
    const std::string& email, const std::string& password) const {
  // TODO
}
void chrysanthemum::Application::set_password_for_email_user(
    const std::filesystem::path& config_file, const std::string& email,
    const std::string& password) const {
  // TODO
}
void chrysanthemum::Application::list_user(
    const std::filesystem::path& config_file) const {
  // TODO
}
void chrysanthemum::Application::add_role_for_user(
    const std::filesystem::path& config_file, const std::string& role,
    const std::string& user) const {
  // TODO
}
void chrysanthemum::Application::remove_role_from_user(
    const std::filesystem::path& config_file, const std::string& role,
    const std::string& user) const {
  // TODO
}
