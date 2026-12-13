#pragma once

#include "chrysanthemum/env.hpp"
#include "palmSchema.h"

#include <graphqlservice/JSONResponse.h>

namespace chrysanthemum {
namespace graphql {
// class Succeed {
//  public:
//   const std::string& getCreatedAt() const noexcept { return ""; }

//  private:
// };

class Query {
 public:
  explicit Query(std::shared_ptr<chrysanthemum::Context> context) noexcept
      : _context(std::move(context)) {}
  ::graphql::service::AwaitableScalar<std::string> getApiVersion() const noexcept;

 private:
  std::shared_ptr<chrysanthemum::Context> _context;
};

class Mutation  {
 public:
  explicit Mutation(std::shared_ptr<chrysanthemum::Context> context)
      : _context(std::move(context)) {}
  ::graphql::service::AwaitableScalar<std::string> applySetLocale()  noexcept;

 private:
  std::shared_ptr<chrysanthemum::Context> _context;
};
}  // namespace graphql
}  // namespace chrysanthemum
