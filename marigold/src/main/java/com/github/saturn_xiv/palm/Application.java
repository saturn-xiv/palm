package com.github.saturn_xiv.palm;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.sql.SQLException;
import java.util.Properties;

import org.apache.commons.cli.CommandLine;
import org.apache.commons.cli.CommandLineParser;
import org.apache.commons.cli.DefaultParser;
import org.apache.commons.cli.Option;
import org.apache.commons.cli.Options;
import org.apache.commons.cli.ParseException;
import org.apache.commons.cli.help.HelpFormatter;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

import com.zaxxer.hikari.HikariConfig;
import com.zaxxer.hikari.HikariDataSource;

import liquibase.util.LiquibaseUtil;

/**
 * Hello world!
 */
public class Application {
    public static void main(String[] args) throws IOException, ParseException, SQLException {
        Properties props = new Properties();

        var options = new Options();
        options.addOption(Option.builder("h")
                .longOpt("help")
                .desc("Print this help message")
                .get());

        options.addOption(Option.builder("v")
                .longOpt("version")
                .desc("Print version")
                .get());
        options.addOption(Option.builder("c")
                .longOpt("config")
                .hasArg()
                .desc("Configuration file path (default config.properties)")
                .get());
        options.addOption(Option.builder("p")
                .longOpt("port")
                .hasArg()
                .type(Integer.class)
                .desc("gRPC port (default 8080)")
                .get());

        CommandLineParser parser = new DefaultParser();
        var formatter = HelpFormatter.builder().get();
        CommandLine command = parser.parse(options, args);
        if (command.hasOption("help")) {
            formatter.printHelp("myapp", "Header text", options, "Footer text", true);
            return;
        }
        if (command.hasOption("version")) {
            System.out.println("v2021");
            return;
        }

        logger.debug("Liquibase v{}", LiquibaseUtil.getBuildVersionInfo());
        final String config = command.hasOption("config")
                ? command.getOptionValue("config")
                : "config.properties";
        final int port = command.hasOption("port")
                ? command.getParsedOptionValue("port")
                : 8080;

        logger.info("load {}", config);
        try (var reader = Files.newBufferedReader(Path.of(config), StandardCharsets.UTF_8)) {
            props.load(reader);
            var hikariConfig = new HikariConfig();
            hikariConfig.setJdbcUrl(props.getProperty("datasource.url"));
            hikariConfig.setUsername(props.getProperty("datasource.user"));
            hikariConfig.setPassword(props.getProperty("datasource.password"));
            hikariConfig.setMaximumPoolSize(Integer.parseInt(props.getProperty("datasource.pool-size", "16")));

            logger.info("connect datasource {}", hikariConfig.getJdbcUrl());
            try (var dataSource = new HikariDataSource(hikariConfig)) {
                try (var con = dataSource.getConnection()) {
                    try {
                        var schema = new Schema(con);
                        schema.migrate();
                    } catch (Exception e) {
                        logger.error("Failed to run the migrations", e);
                        return;
                    }
                }

                var rpcServer = new GRpcServer(dataSource);
                rpcServer.startUp(port);
            }

        }
    }

    private final static Logger logger = LoggerFactory.getLogger(Application.class);
}
