package com.github.saturn_xiv.palm;

import javax.sql.DataSource;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

public class GRpcServer {
    public GRpcServer(DataSource dataSource) {
        this.dataSource = dataSource;
    }

    public void startUp(int port) {
        logger.info("Listening gRPC server on http://0.0.0.0:{}", port);
    }

    private DataSource dataSource;

    private final static Logger logger = LoggerFactory.getLogger(Application.class);
}
