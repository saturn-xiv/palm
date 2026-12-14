import * as jspb from 'google-protobuf'



export class WechatPayBillPullRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: WechatPayBillPullRequest.AsObject);
  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): WechatPayBillPullRequest.AsObject;
  static toObject(includeInstance: boolean, msg: WechatPayBillPullRequest): WechatPayBillPullRequest.AsObject;
  static serializeBinaryToWriter(message: WechatPayBillPullRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): WechatPayBillPullRequest;
  static deserializeBinaryFromReader(message: WechatPayBillPullRequest, reader: jspb.BinaryReader): WechatPayBillPullRequest;
}

export namespace WechatPayBillPullRequest {
  export type AsObject = {
  };
}

export class WechatPayBillPullResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: WechatPayBillPullResponse.AsObject);
  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): WechatPayBillPullResponse.AsObject;
  static toObject(includeInstance: boolean, msg: WechatPayBillPullResponse): WechatPayBillPullResponse.AsObject;
  static serializeBinaryToWriter(message: WechatPayBillPullResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): WechatPayBillPullResponse;
  static deserializeBinaryFromReader(message: WechatPayBillPullResponse, reader: jspb.BinaryReader): WechatPayBillPullResponse;
}

export namespace WechatPayBillPullResponse {
  export type AsObject = {
  };
}

export class GoogleSignInUrlRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleSignInUrlRequest.AsObject);
  getRedirectUri(): string;
  setRedirectUri(value: string): GoogleSignInUrlRequest;

  getScopesList(): Array<string>;
  setScopesList(value: Array<string>): GoogleSignInUrlRequest;
  clearScopesList(): GoogleSignInUrlRequest;
  addScopes(value: string, index?: number): GoogleSignInUrlRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleSignInUrlRequest.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleSignInUrlRequest): GoogleSignInUrlRequest.AsObject;
  static serializeBinaryToWriter(message: GoogleSignInUrlRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleSignInUrlRequest;
  static deserializeBinaryFromReader(message: GoogleSignInUrlRequest, reader: jspb.BinaryReader): GoogleSignInUrlRequest;
}

export namespace GoogleSignInUrlRequest {
  export type AsObject = {
    redirectUri: string;
    scopesList: Array<string>;
  };
}

export class GoogleSignInUrlResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleSignInUrlResponse.AsObject);
  getAuthorizationUrl(): string;
  setAuthorizationUrl(value: string): GoogleSignInUrlResponse;

  getState(): string;
  setState(value: string): GoogleSignInUrlResponse;

  getClientId(): string;
  setClientId(value: string): GoogleSignInUrlResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleSignInUrlResponse.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleSignInUrlResponse): GoogleSignInUrlResponse.AsObject;
  static serializeBinaryToWriter(message: GoogleSignInUrlResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleSignInUrlResponse;
  static deserializeBinaryFromReader(message: GoogleSignInUrlResponse, reader: jspb.BinaryReader): GoogleSignInUrlResponse;
}

export namespace GoogleSignInUrlResponse {
  export type AsObject = {
    authorizationUrl: string;
    state: string;
    clientId: string;
  };
}

export class GoogleFetchTokenRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleFetchTokenRequest.AsObject);
  getAuthorizationResponse(): string;
  setAuthorizationResponse(value: string): GoogleFetchTokenRequest;

  getState(): string;
  setState(value: string): GoogleFetchTokenRequest;

  getScopesList(): Array<string>;
  setScopesList(value: Array<string>): GoogleFetchTokenRequest;
  clearScopesList(): GoogleFetchTokenRequest;
  addScopes(value: string, index?: number): GoogleFetchTokenRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleFetchTokenRequest.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleFetchTokenRequest): GoogleFetchTokenRequest.AsObject;
  static serializeBinaryToWriter(message: GoogleFetchTokenRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleFetchTokenRequest;
  static deserializeBinaryFromReader(message: GoogleFetchTokenRequest, reader: jspb.BinaryReader): GoogleFetchTokenRequest;
}

export namespace GoogleFetchTokenRequest {
  export type AsObject = {
    authorizationResponse: string;
    state: string;
    scopesList: Array<string>;
  };
}

export class GoogleFetchTokenResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleFetchTokenResponse.AsObject);
  getCredentials(): GoogleFetchTokenResponse.Credentials | undefined;
  setCredentials(value?: GoogleFetchTokenResponse.Credentials): GoogleFetchTokenResponse;
  hasCredentials(): boolean;
  clearCredentials(): GoogleFetchTokenResponse;

  getClientId(): string;
  setClientId(value: string): GoogleFetchTokenResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleFetchTokenResponse.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleFetchTokenResponse): GoogleFetchTokenResponse.AsObject;
  static serializeBinaryToWriter(message: GoogleFetchTokenResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleFetchTokenResponse;
  static deserializeBinaryFromReader(message: GoogleFetchTokenResponse, reader: jspb.BinaryReader): GoogleFetchTokenResponse;
}

export namespace GoogleFetchTokenResponse {
  export type AsObject = {
    credentials?: GoogleFetchTokenResponse.Credentials.AsObject;
    clientId: string;
  };

  export class Credentials extends jspb.Message {
    constructor();
    constructor(opt_data?: Credentials.AsObject);
    getToken(): string;
    setToken(value: string): Credentials;

    getRefreshToken(): string;
    setRefreshToken(value: string): Credentials;

    getGrantedScopesList(): Array<string>;
    setGrantedScopesList(value: Array<string>): Credentials;
    clearGrantedScopesList(): Credentials;
    addGrantedScopes(value: string, index?: number): Credentials;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Credentials.AsObject;
    static toObject(includeInstance: boolean, msg: Credentials): Credentials.AsObject;
    static serializeBinaryToWriter(message: Credentials, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Credentials;
    static deserializeBinaryFromReader(message: Credentials, reader: jspb.BinaryReader): Credentials;
  }

  export namespace Credentials {
    export type AsObject = {
      token: string;
      refreshToken: string;
      grantedScopesList: Array<string>;
    };
  }

}

export class GoogleRevokeResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleRevokeResponse.AsObject);
  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleRevokeResponse.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleRevokeResponse): GoogleRevokeResponse.AsObject;
  static serializeBinaryToWriter(message: GoogleRevokeResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleRevokeResponse;
  static deserializeBinaryFromReader(message: GoogleRevokeResponse, reader: jspb.BinaryReader): GoogleRevokeResponse;
}

export namespace GoogleRevokeResponse {
  export type AsObject = {
  };
}

export class GoogleUserInfoResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: GoogleUserInfoResponse.AsObject);
  getSub(): string;
  setSub(value: string): GoogleUserInfoResponse;

  getEmail(): string;
  setEmail(value: string): GoogleUserInfoResponse;

  getEmailVerified(): boolean;
  setEmailVerified(value: boolean): GoogleUserInfoResponse;

  getName(): string;
  setName(value: string): GoogleUserInfoResponse;
  hasName(): boolean;
  clearName(): GoogleUserInfoResponse;

  getGivenName(): string;
  setGivenName(value: string): GoogleUserInfoResponse;
  hasGivenName(): boolean;
  clearGivenName(): GoogleUserInfoResponse;

  getFamilyName(): string;
  setFamilyName(value: string): GoogleUserInfoResponse;
  hasFamilyName(): boolean;
  clearFamilyName(): GoogleUserInfoResponse;

  getPicture(): string;
  setPicture(value: string): GoogleUserInfoResponse;
  hasPicture(): boolean;
  clearPicture(): GoogleUserInfoResponse;

  getLocale(): string;
  setLocale(value: string): GoogleUserInfoResponse;
  hasLocale(): boolean;
  clearLocale(): GoogleUserInfoResponse;

  getHostedDomain(): string;
  setHostedDomain(value: string): GoogleUserInfoResponse;
  hasHostedDomain(): boolean;
  clearHostedDomain(): GoogleUserInfoResponse;

  getGender(): string;
  setGender(value: string): GoogleUserInfoResponse;
  hasGender(): boolean;
  clearGender(): GoogleUserInfoResponse;

  getLink(): string;
  setLink(value: string): GoogleUserInfoResponse;
  hasLink(): boolean;
  clearLink(): GoogleUserInfoResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): GoogleUserInfoResponse.AsObject;
  static toObject(includeInstance: boolean, msg: GoogleUserInfoResponse): GoogleUserInfoResponse.AsObject;
  static serializeBinaryToWriter(message: GoogleUserInfoResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): GoogleUserInfoResponse;
  static deserializeBinaryFromReader(message: GoogleUserInfoResponse, reader: jspb.BinaryReader): GoogleUserInfoResponse;
}

export namespace GoogleUserInfoResponse {
  export type AsObject = {
    sub: string;
    email: string;
    emailVerified: boolean;
    name?: string;
    givenName?: string;
    familyName?: string;
    picture?: string;
    locale?: string;
    hostedDomain?: string;
    gender?: string;
    link?: string;
  };

  export enum NameCase {
    _NAME_NOT_SET = 0,
    NAME = 4,
  }

  export enum GivenNameCase {
    _GIVEN_NAME_NOT_SET = 0,
    GIVEN_NAME = 5,
  }

  export enum FamilyNameCase {
    _FAMILY_NAME_NOT_SET = 0,
    FAMILY_NAME = 6,
  }

  export enum PictureCase {
    _PICTURE_NOT_SET = 0,
    PICTURE = 7,
  }

  export enum LocaleCase {
    _LOCALE_NOT_SET = 0,
    LOCALE = 8,
  }

  export enum HostedDomainCase {
    _HOSTED_DOMAIN_NOT_SET = 0,
    HOSTED_DOMAIN = 9,
  }

  export enum GenderCase {
    _GENDER_NOT_SET = 0,
    GENDER = 10,
  }

  export enum LinkCase {
    _LINK_NOT_SET = 0,
    LINK = 11,
  }
}

