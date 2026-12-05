import { useState } from "react";
import Button from "@mui/material/Button";
import FormLabel from "@mui/material/FormLabel";
import FormControl from "@mui/material/FormControl";
import TextField from "@mui/material/TextField";
import Box from "@mui/material/Box";
import Alert from "@mui/material/Alert";
import { zodResolver } from "@hookform/resolvers/zod";
import { useForm } from "react-hook-form";
import { FormattedMessage, useIntl } from "react-intl";
import dayjs from "dayjs";

import {
  EMAIL_PLACEHOLDER,
  PASSWORD_PLACEHOLDER,
  SignUpByEmailFormSchema,
  type SignUpByEmailFormData,
} from "../../../../api/portal";
import { get as get_locale } from "../../../../locales";
import { sign_up } from "../../../../api/portal/user/by-email";
import { ROOT_SERVER_ERROR } from "../..";

const Widget = () => {
  const [succeed, setSucceed] = useState<boolean>(false);
  const intl = useIntl();
  const {
    register,
    handleSubmit,
    setError,
    formState: { errors, isSubmitting },
  } = useForm<SignUpByEmailFormData>({
    resolver: zodResolver(SignUpByEmailFormSchema),
  });

  const onSubmit = async (data: SignUpByEmailFormData) => {
    try {
      await sign_up(
        data.name,
        data.email,
        data.password,
        get_locale(),
        dayjs.tz.guess(),
      );
      setSucceed(true);
    } catch (e) {
      if (e instanceof Error) {
        setError(ROOT_SERVER_ERROR, { message: e.message });
      }
    }
  };

  return (
    <Box
      component="form"
      onSubmit={handleSubmit(onSubmit)}
      noValidate
      sx={{ display: "flex", flexDirection: "column", width: "100%", gap: 2 }}
    >
      {succeed && (
        <Alert severity="success">
          <FormattedMessage id="portal.pages.anonymous.users.by-email.sign-up.instruction" />
        </Alert>
      )}
      {errors.root?.server && (
        <Alert severity="error">{errors.root.server.message}</Alert>
      )}
      <FormControl>
        <FormLabel htmlFor="name">
          <FormattedMessage id="fields.username.label" />
        </FormLabel>
        <TextField
          {...register("name")}
          error={errors.name !== undefined}
          helperText={errors.name?.message || ""}
          placeholder={intl.formatMessage({
            id: "fields.username.placeholder",
          })}
          autoComplete="username"
          fullWidth
          variant="outlined"
          color={errors.name ? "error" : "primary"}
        />
      </FormControl>
      <FormControl>
        <FormLabel htmlFor="email">
          <FormattedMessage id="fields.email.label" />
        </FormLabel>
        <TextField
          {...register("email")}
          error={errors.email !== undefined}
          helperText={errors.email?.message || ""}
          placeholder={EMAIL_PLACEHOLDER}
          autoComplete="email"
          fullWidth
          variant="outlined"
          color={errors.email ? "error" : "primary"}
        />
      </FormControl>
      <FormControl>
        <Box sx={{ display: "flex", justifyContent: "space-between" }}>
          <FormLabel htmlFor="password">
            <FormattedMessage id="fields.password.label" />
          </FormLabel>
        </Box>
        <TextField
          {...register("password")}
          error={errors.password !== undefined}
          helperText={errors.password?.message || ""}
          placeholder={PASSWORD_PLACEHOLDER}
          type="password"
          autoComplete="current-password"
          fullWidth
          variant="outlined"
          color={errors.password ? "error" : "primary"}
        />
      </FormControl>
      <FormControl>
        <Box sx={{ display: "flex", justifyContent: "space-between" }}>
          <FormLabel htmlFor="passwordConfirmation">
            <FormattedMessage id="fields.password-confirmation.label" />
          </FormLabel>
        </Box>
        <TextField
          {...register("passwordConfirmation")}
          error={errors.passwordConfirmation !== undefined}
          helperText={errors.passwordConfirmation?.message || ""}
          placeholder={PASSWORD_PLACEHOLDER}
          type="password"
          fullWidth
          variant="outlined"
          color={errors.passwordConfirmation ? "error" : "primary"}
        />
      </FormControl>
      <Button
        disabled={isSubmitting}
        type="submit"
        fullWidth
        variant="contained"
      >
        <FormattedMessage id="portal.pages.anonymous.users.sign-up.request" />
      </Button>
    </Box>
  );
};

export default Widget;
