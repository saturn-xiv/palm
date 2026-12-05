package com.github.saturn_xiv.palm.marigold.etc;

import java.util.Collections;
import java.util.Optional;

import org.springframework.graphql.server.WebGraphQlInterceptor;
import org.springframework.graphql.server.WebGraphQlRequest;
import org.springframework.graphql.server.WebGraphQlResponse;
import org.springframework.stereotype.Component;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import reactor.core.publisher.Mono;

@Component
public class GraphqlClientIpInterceptor implements WebGraphQlInterceptor {

    @Override
    public Mono<WebGraphQlResponse> intercept(WebGraphQlRequest request, Chain chain) {
        final var clientIp = detect(request).orElse("n/a");
        request.configureExecutionInput((executionInput, builder) -> builder
                .graphQLContext(Collections.singletonMap(KEY, clientIp)).build());

        return chain.next(request);
    }

    private Optional<String> detect(WebGraphQlRequest request) {

        {
            final String xForwardedFor = request.getHeaders().getFirst("X-Forwarded-For");
            if (xForwardedFor != null && !xForwardedFor.isBlank()) {
                return Optional.of(xForwardedFor.split(",")[0].trim());
            }
        }

        {
            final String xRealIp = request.getHeaders().getFirst("X-Real-IP");
            if (xRealIp != null && !xRealIp.isBlank()) {
                return Optional.of(xRealIp.trim());
            }
        }

        if (RequestContextHolder.getRequestAttributes() instanceof ServletRequestAttributes attributes) {
            var servletRequest = attributes.getRequest();
            return Optional.of(servletRequest.getRemoteAddr());
        }

        return Optional.empty();
    }

    public final static String KEY = "client-ip";
}
