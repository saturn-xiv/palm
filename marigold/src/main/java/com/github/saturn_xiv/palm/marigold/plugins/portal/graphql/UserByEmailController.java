package com.github.saturn_xiv.palm.marigold.plugins.portal.graphql;

import java.security.GeneralSecurityException;
import java.time.Duration;
import java.time.ZoneId;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.beans.factory.annotation.Value;
import org.springframework.graphql.data.method.annotation.Argument;
import org.springframework.graphql.data.method.annotation.ContextValue;
import org.springframework.graphql.data.method.annotation.MutationMapping;
import org.springframework.graphql.execution.ErrorType;
import org.springframework.security.crypto.password.PasswordEncoder;
import org.springframework.stereotype.Controller;

import com.fasterxml.jackson.annotation.JsonProperty;
import com.github.saturn_xiv.palm.marigold.etc.GraphqlClientIpInterceptor;
import com.github.saturn_xiv.palm.marigold.plugins.portal.controllers.responses.Succeed;
import com.github.saturn_xiv.palm.marigold.plugins.portal.graphql.UserController.TokenPayload;
import com.github.saturn_xiv.palm.marigold.plugins.portal.graphql.requests.SignUpByEmailRequest;
import com.github.saturn_xiv.palm.marigold.plugins.portal.graphql.responses.SignInResponse;
import com.github.saturn_xiv.palm.marigold.plugins.portal.models.user.ByEmail;
import com.github.saturn_xiv.palm.marigold.plugins.portal.queues.MessageSender;
import com.github.saturn_xiv.palm.marigold.plugins.portal.repositories.EmailUserRepository;
import com.github.saturn_xiv.palm.marigold.plugins.portal.services.I18nService;
import com.github.saturn_xiv.palm.marigold.plugins.portal.services.UserService;
import com.github.saturn_xiv.palm.marigold.plugins.portal.utils.tink.Jwt;
import com.github.saturn_xiv.palm.plugins.email.v1.Task;
import com.github.saturn_xiv.palm.plugins.portal.v1.UserIndexResponse;
import com.github.saturn_xiv.palm.plugins.portal.v1.UserIndexResponse.Item.Type;

import graphql.GraphqlErrorException;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Email;
import jakarta.validation.constraints.NotBlank;
import tools.jackson.databind.ObjectMapper;

@Controller("portal.g.user.by-email")
public class UserByEmailController {
    @MutationMapping
    public Succeed signUpByEmail(@Argument @Valid SignUpByEmailRequest request,
            @ContextValue(name = GraphqlClientIpInterceptor.KEY) String clientIp) {
        final var email = HomeController.email(request.email());
        final var password = HomeController.password(request.password());
        logger.warn("sign up by email {}<{}>", request.name(), email);

        try {
            userService.signUp(request.name(), email, password,
                    Locale.forLanguageTag(request.lang()),
                    ZoneId.of(request.timezone()), clientIp);
            final var it = emailUserRepository.findByEmail(email).get();
            sendEmail(it, Action.Confirm, request.home());
            return new Succeed();
        } catch (GeneralSecurityException e) {
            throw GraphqlErrorException.newErrorException().cause(e).build();
        }
    }

    @MutationMapping
    public SignInResponse signInByEmail(@Argument @Email @NotBlank String email,
            @Argument @NotBlank String password, @ContextValue(name = GraphqlClientIpInterceptor.KEY) String clientIp) {
        var it = emailUserRepository.findByEmail(email.trim().toLowerCase()).get();
        if (!it.isAvailable()) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN).build();
        }
        if (!passwordEncoder.matches(password, it.getPassword())) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.UNAUTHORIZED)
                    .message("Wrong password").build();
        }

        userService.signIn(it.getUser(), it.getEmail(), clientIp);
        return new SignInResponse(it.getUser(), it.getSn(), Type.EMAIL);
    }

    @MutationMapping
    public Succeed confirmForEmailUser(@Argument @Email @NotBlank String email, @Argument @NotBlank String home) {
        final var it = emailUserRepository.findByEmail(email).get();
        if (it.getConfirmedAt() != null) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN)
                    .message("User is already confirmed").build();
        }
        if (it.getLockedAt() != null) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN)
                    .message("User is locked").build();
        }
        try {
            sendEmail(it, Action.Confirm, home);
            return new Succeed();
        } catch (GeneralSecurityException e) {
            throw GraphqlErrorException.newErrorException().cause(e).build();
        }
    }

    @MutationMapping
    public Succeed confirmEmailUserByToken(@Argument @NotBlank String token,
            @ContextValue(name = GraphqlClientIpInterceptor.KEY) String clientIp) {
        // TODO
        return new Succeed();
    }

    @MutationMapping
    public Succeed unlockForEmailUser(@Argument @Email @NotBlank String email, @Argument @NotBlank String home) {
        final var it = emailUserRepository.findByEmail(email).get();
        if (it.getConfirmedAt() == null) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN)
                    .message("User isn't confirmed yet").build();
        }
        if (it.getLockedAt() == null) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN)
                    .message("User isn't locked").build();
        }
        try {
            sendEmail(it, Action.Unlock, home);
            return new Succeed();
        } catch (GeneralSecurityException e) {
            throw GraphqlErrorException.newErrorException().cause(e).build();
        }
    }

    @MutationMapping
    public Succeed unlockEmailUserByToken(@Argument @NotBlank String token,
            @ContextValue(name = GraphqlClientIpInterceptor.KEY) String clientIp) {
        // TODO
        return new Succeed();
    }

    @MutationMapping
    public Succeed forgotPasswordForEmailUser(@Argument @Email @NotBlank String email,
            @Argument @NotBlank String home) {
        final var it = emailUserRepository.findByEmail(email).get();
        if (!it.isAvailable()) {
            throw GraphqlErrorException.newErrorException().errorClassification(ErrorType.FORBIDDEN)
                    .message("User isn't available").build();
        }
        try {
            sendEmail(it, Action.ResetPassword, home);
            return new Succeed();
        } catch (GeneralSecurityException e) {
            throw GraphqlErrorException.newErrorException().cause(e).build();
        }
    }

    @MutationMapping
    public Succeed resetPasswordForEmailUser(@Argument @NotBlank String token,
            @Argument @NotBlank String password, @ContextValue(name = GraphqlClientIpInterceptor.KEY) String clientIp) {
        // final var _new_password = HomeController.password(password);

        // TODO
        return new Succeed();
    }

    enum Action {
        @JsonProperty("confirm")
        Confirm,
        @JsonProperty("unlock")
        Unlock,
        @JsonProperty("reset-password")
        ResetPassword
    }

    record EmailArgs(String token, String recipient, String home) {
    }

    private void sendEmail(ByEmail emailUser, Action action_, String home) throws GeneralSecurityException {
        final var action = objectMapper.writeValueAsString(action_);
        final var token = this.jwt.sign(issuer, emailUser.getSn(), new ArrayList<>(List.of(action)),
                new TokenPayload(UserIndexResponse.Item.Type.EMAIL),
                Duration.ofMinutes(5));
        var args = new EmailArgs(token, emailUser.getName(), home);
        final var subject = i18nService.t(emailUser.getUser().getLang(),
                String.format("portal.emails.user.%s.subject", action), args);
        final var body = i18nService.t(emailUser.getUser().getLang(),
                String.format("portal.emails.user.%s.body", action), args);

        messageSender.produce(emailQueue, Task.newBuilder().setSubject(subject)
                .addTo(Task.Address.newBuilder().setName(emailUser.getName()).setEmail(emailUser.getEmail()).build())
                .setBody(Task.Body.newBuilder().setContent(body).setHtml(Task.Html.FOUNDATION).build()).build());
    }

    @Resource
    UserService userService;
    @Resource
    EmailUserRepository emailUserRepository;
    @Resource
    MessageSender messageSender;
    @Resource
    PasswordEncoder passwordEncoder;
    @Resource
    I18nService i18nService;
    @Resource
    Jwt jwt;
    @Resource
    ObjectMapper objectMapper;
    @Value("${palm.portal.jwt.issuer}")
    String issuer;
    @Value("${palm.queues.portal.email-send}")
    String emailQueue;

    private final static Logger logger = LoggerFactory.getLogger(UserByEmailController.class);
}
