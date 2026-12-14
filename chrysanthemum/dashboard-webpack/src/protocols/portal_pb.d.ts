import * as jspb from 'google-protobuf'

import * as google_protobuf_empty_pb from 'google-protobuf/google/protobuf/empty_pb'; // proto import: "google/protobuf/empty.proto"
import * as google_protobuf_timestamp_pb from 'google-protobuf/google/protobuf/timestamp_pb'; // proto import: "google/protobuf/timestamp.proto"


export class PasswordBox extends jspb.Message {
  constructor();
  constructor(opt_data?: PasswordBox.AsObject);
  getPayload(): string;
  setPayload(value: string): PasswordBox;

  getSalt(): number;
  setSalt(value: number): PasswordBox;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): PasswordBox.AsObject;
  static toObject(includeInstance: boolean, msg: PasswordBox): PasswordBox.AsObject;
  static serializeBinaryToWriter(message: PasswordBox, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): PasswordBox;
  static deserializeBinaryFromReader(message: PasswordBox, reader: jspb.BinaryReader): PasswordBox;
}

export namespace PasswordBox {
  export type AsObject = {
    payload: string;
    salt: number;
  };
}

export class Page extends jspb.Message {
  constructor();
  constructor(opt_data?: Page.AsObject);
  getIndex(): number;
  setIndex(value: number): Page;

  getSize(): number;
  setSize(value: number): Page;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Page.AsObject;
  static toObject(includeInstance: boolean, msg: Page): Page.AsObject;
  static serializeBinaryToWriter(message: Page, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Page;
  static deserializeBinaryFromReader(message: Page, reader: jspb.BinaryReader): Page;
}

export namespace Page {
  export type AsObject = {
    index: number;
    size: number;
  };
}

export class Pagination extends jspb.Message {
  constructor();
  constructor(opt_data?: Pagination.AsObject);
  getTotal(): number;
  setTotal(value: number): Pagination;

  getIndex(): number;
  setIndex(value: number): Pagination;

  getSize(): number;
  setSize(value: number): Pagination;

  getPages(): number;
  setPages(value: number): Pagination;

  getNext(): boolean;
  setNext(value: boolean): Pagination;

  getPrevious(): boolean;
  setPrevious(value: boolean): Pagination;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Pagination.AsObject;
  static toObject(includeInstance: boolean, msg: Pagination): Pagination.AsObject;
  static serializeBinaryToWriter(message: Pagination, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Pagination;
  static deserializeBinaryFromReader(message: Pagination, reader: jspb.BinaryReader): Pagination;
}

export namespace Pagination {
  export type AsObject = {
    total: number;
    index: number;
    size: number;
    pages: number;
    next: boolean;
    previous: boolean;
  };
}

export class UserOauth2State extends jspb.Message {
  constructor();
  constructor(opt_data?: UserOauth2State.AsObject);
  getType(): UserOauth2State.Type;
  setType(value: UserOauth2State.Type): UserOauth2State;

  getUser(): string;
  setUser(value: string): UserOauth2State;
  hasUser(): boolean;
  clearUser(): UserOauth2State;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserOauth2State.AsObject;
  static toObject(includeInstance: boolean, msg: UserOauth2State): UserOauth2State.AsObject;
  static serializeBinaryToWriter(message: UserOauth2State, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserOauth2State;
  static deserializeBinaryFromReader(message: UserOauth2State, reader: jspb.BinaryReader): UserOauth2State;
}

export namespace UserOauth2State {
  export type AsObject = {
    type: UserOauth2State.Type;
    user?: string;
  };

  export enum Type {
    GOOGLE = 0,
    WECHAT = 1,
    FACEBOOK = 2,
  }

  export enum UserCase {
    _USER_NOT_SET = 0,
    USER = 2,
  }
}

export class UserTokenPayload extends jspb.Message {
  constructor();
  constructor(opt_data?: UserTokenPayload.AsObject);
  getType(): UserType;
  setType(value: UserType): UserTokenPayload;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserTokenPayload.AsObject;
  static toObject(includeInstance: boolean, msg: UserTokenPayload): UserTokenPayload.AsObject;
  static serializeBinaryToWriter(message: UserTokenPayload, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserTokenPayload;
  static deserializeBinaryFromReader(message: UserTokenPayload, reader: jspb.BinaryReader): UserTokenPayload;
}

export namespace UserTokenPayload {
  export type AsObject = {
    type: UserType;
  };
}

export class SiteHeartbeatResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: SiteHeartbeatResponse.AsObject);
  getVersion(): string;
  setVersion(value: string): SiteHeartbeatResponse;

  getBuildTime(): string;
  setBuildTime(value: string): SiteHeartbeatResponse;

  getCreatedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
  setCreatedAt(value?: google_protobuf_timestamp_pb.Timestamp): SiteHeartbeatResponse;
  hasCreatedAt(): boolean;
  clearCreatedAt(): SiteHeartbeatResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): SiteHeartbeatResponse.AsObject;
  static toObject(includeInstance: boolean, msg: SiteHeartbeatResponse): SiteHeartbeatResponse.AsObject;
  static serializeBinaryToWriter(message: SiteHeartbeatResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): SiteHeartbeatResponse;
  static deserializeBinaryFromReader(message: SiteHeartbeatResponse, reader: jspb.BinaryReader): SiteHeartbeatResponse;
}

export namespace SiteHeartbeatResponse {
  export type AsObject = {
    version: string;
    buildTime: string;
    createdAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
  };
}

export enum UserType {
  EMAIL = 0,
  SMS = 1,
  GOOGLE_OAUTH2 = 11,
  WECHAT_OAUTH2 = 12,
  WECHAT_MINI_PROGRAM = 13,
  FACEBOOK_OAUTH2 = 14,
}
