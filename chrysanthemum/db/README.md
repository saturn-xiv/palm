# DATABASE

```bash
# Install PostgreSql driver
liquibase lpm add postgresql

cp staging.properties liquibase.properties # OR: --defaults-file=staging.properties
liquibase update
liquibase rollback-count --count=1
```
