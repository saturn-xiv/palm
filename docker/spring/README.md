# SPRING

## Usage

- add to `/etc/sysctl.d/60-palm.conf` and then `reboot` or `sysctl --system`

  ```text
  vm.overcommit_memory = 1
  vm.max_map_count = 262144
  ```

- start container [dashboard](http://localhost:10001)

  ```bash
  $ cd ~/mnt/
  # setting remote ssh login
  $ touch authorized_keys
  # start a spring container
  $ ~/workspace/saturn-xiv/palm/docker/spring/start.sh

  # SSH into the container
  > ssh -p 10022 deploy@127.0.0.1
  ```

- PostgreSql

  ```bash
  $ psql -h 127.0.0.1 -p 5432 -U postgres
  > SELECT VERSION();
  ```

- MySql

  ```bash
  # reset root's password
  > sudo mariadb-secure-installation
  mariadb -h 127.0.0.1 -P 3306 -u root -p
  ```

- Redis

  ```bash
  # init redis cluster
  > /etc/redis/clusters-init.sh
  # connect to redis cluster
  $ redis-cli -c -h 127.0.0.1 -p 6371
  # check cluster status
  $ redis-cli --cluster check 127.0.0.1:6371
  ```

- RabbitMQ [dashboard](http://localhost:15672) (`guest:guest`)

- Php [info.php](http://localhost:18089/info.php) [XDebug](https://wiki.archlinux.org/index.php/PHP#XDebug) [XDebug mode](https://xdebug.org/docs/install#mode) [ERR_UNSAFE_PORT](https://stackoverflow.com/questions/58284965/after-publishing-all-code-getting-err-unsafe-port-on-chrome)

  ```bash
  php -r "var_dump(extension_loaded('xdebug'));"
  ```

- OpenSearch

  ```bash
  # show info
  curl "http://localhost:9200"
  curl "http://localhost:9200/_cat/plugins"
  curl "http://localhost:9200/_cat/allocation"
  # list indexes
  curl -X GET "http://localhost:9200/_cat/indices?v"
  ```

  - flood-stage watermark

    ```bash
    curl "http://localhost:9200/_cluster/health/"
    curl "http://localhost:9200/_cluster/settings"
    ```

- Vcpkg
  - Upgrade

    ```bash
    $HOME/local/vcpkg/vcpkg upgrade --no-dry-run
    ```

- swift override the system clang `$HOME/.zprofile`

## Issues

<!-- TODO -->

- Xdebug:[Step Debug] could not connect to debugging client. Tried:0.0.0.0:9003(through xdebug.client host/xdebug.client port).
- [RabbitMQ and Erlang/OTP Compatibility Matrix](https://www.rabbitmq.com/docs/which-erlang#compatibility-matrix)
