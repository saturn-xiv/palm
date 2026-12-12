#include "chrysanthemum/application.hpp"
#include "chrysanthemum/portal.hpp"

void chrysanthemum::Application::create_user_by_email(
    const toml::table& config, const std::string& email,
    const std::string& name, const std::string& password) const {
  // TODO
}
void chrysanthemum::Application::set_password_for_email_user(
    const toml::table& config, const std::string& email,
    const std::string& password) const {
  // TODO
}
void chrysanthemum::Application::list_user(const toml::table& config) const {
  // TODO
}
void chrysanthemum::Application::add_role_for_user(
    const toml::table& config, const std::string& user,
    const std::string& role) const {
  // TODO
}
void chrysanthemum::Application::remove_role_from_user(
    const toml::table& config, const std::string& user,
    const std::string& role) const {
  // TODO
}
