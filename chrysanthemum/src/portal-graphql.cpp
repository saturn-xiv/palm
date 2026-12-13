#include "chrysanthemum/graphql.hpp"
#include "chrysanthemum/portal.hpp"
#include "palm/version.hpp"

::graphql::service::AwaitableScalar<std::string> chrysanthemum::graphql::Query::getApiVersion() const noexcept {
  return palm::GIT_VERSION;
}

::graphql::service::AwaitableScalar<std::string> chrysanthemum::graphql::Mutation::applySetLocale()  noexcept {
  // TODO
  return "todo";
}
