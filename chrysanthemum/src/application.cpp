#include <cstdlib>
#include <expected>
#include <filesystem>
#include <memory>

#include "chrysanthemum/application.hpp"

#include <hydrangea.grpc.pb.h>
#include <argparse/argparse.hpp>
#include <camellia/camellia.hpp>
#include <palm/version.hpp>

static inline std::optional<toml::table> open_configuration(
    const std::string& file) {
  spdlog::debug("load configuration from {}", file);
  if (!camellia::permission(file)) {
    spdlog::error("file {} isn't exists or too open", file);
    return std::nullopt;
  }
  return toml::parse_file(file);
}

int chrysanthemum::Application::launch(int argc, char** argv) const {
  const std::string version = palm::version();

  const std::string VERSION_LONG = "--version";
  const std::string DEBUG_LONG = "--debug";
  const std::string CONFIG_SHORT = "-c";
  const std::string CONFIG_LONG = "--config";
  const std::string CONFIG_HELP = "configuration file(toml)";
  const std::string CONFIG_DEFAULT_VALUE = "config.toml";
  const int PORT_DEFAULT_VALUE = 8080;
  const std::string PORT_SHORT = "-p";
  const std::string PORT_LONG = "--port";
  const std::string PORT_HELP = "port to listen on";
  const std::string PASSWORD_SHORT = "-p";
  const std::string PASSWORD_LONG = "--password";
  const std::string USER_SHORT = "-u";
  const std::string USER_LONG = "--user-sn";
  const std::string ROLE_SHORT = "-r";
  const std::string ROLE_LONG = "--role-code";
  const std::string NAME_LONG = "--name";
  const std::string EMAIL_SHORT = "-e";
  const std::string EMAIL_LONG = "--email";

  argparse::ArgumentParser program(palm::PROJECT_NAME, version,
                                   argparse::default_arguments::help);

  program.add_description(palm::PROJECT_DESCRIPTION);
  program.add_epilog(palm::PROJECT_HOME);

  program.add_argument("-v", VERSION_LONG).help("show version").flag();
  program.add_argument("-d", DEBUG_LONG).help("run on debug mode").flag();

  argparse::ArgumentParser http_command("http");
  {
    http_command.add_description("start a HTTP server");
    http_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    http_command.add_argument(PORT_SHORT, PORT_LONG)
        .help(PORT_HELP)
        .default_value(PORT_DEFAULT_VALUE)
        .scan<'i', int>()
        .required();
  }

  argparse::ArgumentParser rpc_command("rpc");
  {
    rpc_command.add_description("start a gRPC server");
    rpc_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    rpc_command.add_argument(PORT_SHORT, PORT_LONG)
        .help(PORT_HELP)
        .default_value(PORT_DEFAULT_VALUE)
        .scan<'i', int>()
        .required();
  }

  argparse::ArgumentParser list_user_command("list-user");
  {
    list_user_command.add_description("list all users");
    list_user_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
  }

  argparse::ArgumentParser create_user_by_email_command("create-user-by-email");
  {
    create_user_by_email_command.add_description("create a new email user");
    create_user_by_email_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    create_user_by_email_command.add_argument("-n", NAME_LONG).required();
    create_user_by_email_command.add_argument(EMAIL_SHORT, EMAIL_LONG)
        .required();
    create_user_by_email_command.add_argument(PASSWORD_SHORT, PASSWORD_LONG)
        .required();
  }

  argparse::ArgumentParser set_password_for_email_user_command(
      "set-password-for-email-user");
  {
    set_password_for_email_user_command.add_description(
        "reset password for an email user");
    set_password_for_email_user_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    set_password_for_email_user_command.add_argument(EMAIL_SHORT, EMAIL_LONG)
        .required();
    set_password_for_email_user_command
        .add_argument(PASSWORD_SHORT, PASSWORD_LONG)
        .required();
  }

  argparse::ArgumentParser add_role_for_user_command("add-role-for-user");
  {
    add_role_for_user_command.add_description(
        "add a role(by code) to an user(by UID)");
    add_role_for_user_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    add_role_for_user_command.add_argument(USER_SHORT, USER_LONG).required();
    add_role_for_user_command.add_argument(ROLE_SHORT, ROLE_LONG).required();
  }

  argparse::ArgumentParser remove_role_from_user_command(
      "remove-role-from-user");
  {
    remove_role_from_user_command.add_description(
        "remove a role(by code) from an user(by UID)");
    remove_role_from_user_command.add_argument(CONFIG_SHORT, CONFIG_LONG)
        .help(CONFIG_HELP)
        .default_value(CONFIG_DEFAULT_VALUE)
        .required();
    add_role_for_user_command.add_argument(USER_SHORT, USER_LONG).required();
    add_role_for_user_command.add_argument(ROLE_SHORT, ROLE_LONG).required();
  }

  program.add_subparser(http_command);
  program.add_subparser(rpc_command);
  program.add_subparser(list_user_command);
  program.add_subparser(create_user_by_email_command);
  program.add_subparser(set_password_for_email_user_command);
  program.add_subparser(add_role_for_user_command);
  program.add_subparser(remove_role_from_user_command);

  program.parse_args(argc, argv);

  if (program.get<bool>(VERSION_LONG) == true) {
    std::cout << version << std::endl;
    return EXIT_SUCCESS;
  }

  if (!camellia::init(program.get<bool>(DEBUG_LONG))) {
    return EXIT_FAILURE;
  }

  if (program.is_subcommand_used(http_command)) {
    const std::string config_file = http_command.get<std::string>(CONFIG_LONG);
    auto config = open_configuration(config_file);
    const int port = http_command.get<int>(PORT_LONG);
    return this->http(config.value(), static_cast<uint16_t>(port));
  }

  if (program.is_subcommand_used(rpc_command)) {
    const std::string config_file = rpc_command.get<std::string>(CONFIG_LONG);
    auto config = open_configuration(config_file);
    const int port = rpc_command.get<int>(PORT_LONG);
    return this->rpc(config.value(), static_cast<uint16_t>(port));
  }

  if (program.is_subcommand_used(list_user_command)) {
    const std::string config_file =
        list_user_command.get<std::string>(CONFIG_LONG);
    auto config = open_configuration(config_file);
    return this->list_user(config.value());
  }

  if (program.is_subcommand_used(create_user_by_email_command)) {
    const std::string config_file =
        create_user_by_email_command.get<std::string>(CONFIG_LONG);
    const std::string email =
        create_user_by_email_command.get<std::string>(EMAIL_LONG);
    const std::string name =
        create_user_by_email_command.get<std::string>(NAME_LONG);
    const std::string password =
        create_user_by_email_command.get<std::string>(PASSWORD_LONG);
    auto config = open_configuration(config_file);
    return this->create_user_by_email(config.value(), email, name, password);
  }

  if (program.is_subcommand_used(set_password_for_email_user_command)) {
    const std::string config_file =
        set_password_for_email_user_command.get<std::string>(CONFIG_LONG);
    const std::string email =
        set_password_for_email_user_command.get<std::string>(EMAIL_LONG);
    const std::string password =
        set_password_for_email_user_command.get<std::string>(PASSWORD_LONG);
    auto config = open_configuration(config_file);
    return this->set_password_for_email_user(config.value(), email, password);
  }

  if (program.is_subcommand_used(add_role_for_user_command)) {
    const std::string config_file =
        add_role_for_user_command.get<std::string>(CONFIG_LONG);
    const std::string user =
        add_role_for_user_command.get<std::string>(USER_LONG);
    const std::string role =
        add_role_for_user_command.get<std::string>(ROLE_LONG);
    auto config = open_configuration(config_file);
    return this->add_role_for_user(config.value(), user, role);
  }

  if (program.is_subcommand_used(remove_role_from_user_command)) {
    const std::string config_file =
        remove_role_from_user_command.get<std::string>(CONFIG_LONG);
    const std::string user =
        remove_role_from_user_command.get<std::string>(USER_LONG);
    const std::string role =
        remove_role_from_user_command.get<std::string>(ROLE_LONG);
    auto config = open_configuration(config_file);
    return this->remove_role_from_user(config.value(), user, role);
  }

  std::cout << program.help().str() << std::endl;
  return EXIT_SUCCESS;
}

std::expected<std::shared_ptr<camellia::postgresql::Pool>, std::string>
chrysanthemum::Application::open_postgresql(const toml::table& config) const {
  const std::string key = "postgresql";
  auto postgresql = config[key].as_table();
  if (postgresql == nullptr) {
    const std::string err = std::format("couldn't found {} field", key);
    return std::unexpected(err);
  }
  return camellia::postgresql::open(*postgresql);
}

std::expected<void, std::string> chrysanthemum::Application::init_rabbitmq(
    const toml::table& config) const {
  auto client = camellia::rabbitmq::Client::open(config);
  if (!client) {
    return std::unexpected(client.error());
  }
  std::vector<std::string> queues{
      boost::typeindex::type_id_with_cvr<palm::hydrangea::v1::Task>()
          .pretty_name(),
      boost::typeindex::type_id_with_cvr<palm::portal::v1::EmailTask>()
          .pretty_name()};
  for (const auto& it : queues) {
    const auto res = client->declare_queue(it);
    if (!res) {
      return std::unexpected(res.error());
    }
  }

  return {};
}
