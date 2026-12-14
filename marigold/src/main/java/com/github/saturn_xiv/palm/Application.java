package com.github.saturn_xiv.palm;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

import liquibase.util.LiquibaseUtil;

/**
 * Hello world!
 */
public class Application {
    public static void main(String[] args) {
        logger.debug("Liquibase v{}", LiquibaseUtil.getBuildVersionInfo());
    }

    private final static Logger logger = LoggerFactory.getLogger(Application.class);
}
