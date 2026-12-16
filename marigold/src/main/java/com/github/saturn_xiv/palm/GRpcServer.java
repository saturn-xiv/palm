package com.github.saturn_xiv.palm;

import javax.sql.DataSource;

import org.casbin.adapter.JDBCAdapter;
import org.casbin.jcasbin.main.Enforcer;
import org.casbin.jcasbin.persist.Adapter;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

public class GRpcServer {
    public GRpcServer(DataSource dataSource) throws Exception {
        Adapter adapter = new JDBCAdapter(dataSource);
        this.enforcer = new Enforcer("", adapter);
        // https://github.com/apache/casbin/tree/master/examples
    }

    public void startUp(int port) {

        logger.info("Listening gRPC server on http://0.0.0.0:{}", port);
    }

    private Enforcer enforcer;

    private final static Logger logger = LoggerFactory.getLogger(Application.class);
}
