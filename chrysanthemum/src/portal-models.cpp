#include "chrysanthemum/portal.hpp"

std::string chrysanthemum::portal::dao::version(pqxx::work& tx) {
  return tx.query_value<std::string>("SELECT VERSION()");
}
std::string chrysanthemum::portal::dao::timestamp(pqxx::work& tx) {
  return tx.query_value<std::string>("SELECT CURRENT_TIMESTAMP");
}
