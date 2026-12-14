package com.github.saturn_xiv.palm;

import java.sql.Connection;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

import liquibase.Scope;
import liquibase.command.CommandScope;
import liquibase.database.Database;
import liquibase.database.DatabaseFactory;
import liquibase.database.jvm.JdbcConnection;
import liquibase.resource.ClassLoaderResourceAccessor;

public class Schema {
    public Schema(Connection connection) {
        this.connection = connection;
    }

    public void migrate() throws Exception {
        logger.info("Apply database migrations");
        Database database = DatabaseFactory.getInstance()
                .findCorrectDatabaseImplementation(new JdbcConnection(connection));
        Scope.child(Scope.Attr.resourceAccessor, new ClassLoaderResourceAccessor(), () -> {
            var update = new CommandScope("update");
            update.addArgumentValue("changelogFile", "db/change-logs/master.xml");
            update.addArgumentValue("database", database);
            update.execute();
        });
    }

    private Connection connection;
    private final static Logger logger = LoggerFactory.getLogger(Application.class);
}
