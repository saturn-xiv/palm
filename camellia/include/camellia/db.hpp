#pragma once

#include <condition_variable>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <string>

#include <pqxx/pqxx>
#include <toml++/toml.hpp>

namespace camellia {
namespace postgresql {
class Pool {
 public:
  class Connection {
   public:
    Connection(Pool& pool, std::unique_ptr<pqxx::connection> connection)
        : _pool(pool), _connection(std::move(connection)) {}

    ~Connection() {
      if (this->_connection) {
        this->_pool.release(std::move(this->_connection));
      }
    }

    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
    Connection(Connection&&) noexcept = default;

    pqxx::connection& get() { return *_connection; }
    pqxx::connection* operator->() { return _connection.get(); }

   private:
    Pool& _pool;
    std::unique_ptr<pqxx::connection> _connection;
  };

  Pool(const std::string& url, size_t pool_size) : _url(url) {
    for (auto i = 0; i < pool_size; ++i) {
      _pool.push(std::make_unique<pqxx::connection>(url));
    }
  }

  Connection acquire() {
    std::unique_lock<std::mutex> lock(_mutex);
    _cv.wait(lock, [this] { return !_pool.empty(); });

    auto it = std::move(_pool.front());
    _pool.pop();
    lock.unlock();

    if (!it->is_open()) {
      it = std::make_unique<pqxx::connection>(_url);
    }
    return Connection(*this, std::move(it));
  }

 private:
  void release(std::unique_ptr<pqxx::connection> it) {
    {
      std::lock_guard<std::mutex> lock(_mutex);
      _pool.push(std::move(it));
    }
    _cv.notify_one();
  }

  std::string _url;
  std::queue<std::unique_ptr<pqxx::connection>> _pool;
  std::mutex _mutex;
  std::condition_variable _cv;
};

// https://www.postgresql.org/docs/current/libpq-connect.html#LIBPQ-CONNSTRING
std::shared_ptr<Pool> open(const std::string& host, uint16_t port,
                           const std::string& user,
                           const std::optional<std::string> password,
                           const std::string& db_name, size_t pool_size);
std::shared_ptr<Pool> open(const toml::table& config);

}  // namespace postgresql
}  // namespace camellia
