import * as jspb from 'google-protobuf'

import * as google_protobuf_empty_pb from 'google-protobuf/google/protobuf/empty_pb'; // proto import: "google/protobuf/empty.proto"
import * as google_protobuf_timestamp_pb from 'google-protobuf/google/protobuf/timestamp_pb'; // proto import: "google/protobuf/timestamp.proto"


export class Author extends jspb.Message {
  constructor();
  constructor(opt_data?: Author.AsObject);
  getSn(): string;
  setSn(value: string): Author;

  getName(): string;
  setName(value: string): Author;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Author.AsObject;
  static toObject(includeInstance: boolean, msg: Author): Author.AsObject;
  static serializeBinaryToWriter(message: Author, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Author;
  static deserializeBinaryFromReader(message: Author, reader: jspb.BinaryReader): Author;
}

export namespace Author {
  export type AsObject = {
    sn: string;
    name: string;
  };
}

export class Content extends jspb.Message {
  constructor();
  constructor(opt_data?: Content.AsObject);
  getEditor(): Content.Editor;
  setEditor(value: Content.Editor): Content;

  getBody(): string;
  setBody(value: string): Content;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Content.AsObject;
  static toObject(includeInstance: boolean, msg: Content): Content.AsObject;
  static serializeBinaryToWriter(message: Content, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Content;
  static deserializeBinaryFromReader(message: Content, reader: jspb.BinaryReader): Content;
}

export namespace Content {
  export type AsObject = {
    editor: Content.Editor;
    body: string;
  };

  export enum Editor {
    TEXTAREA = 0,
  }
}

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

export class IdRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: IdRequest.AsObject);
  getId(): number;
  setId(value: number): IdRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): IdRequest.AsObject;
  static toObject(includeInstance: boolean, msg: IdRequest): IdRequest.AsObject;
  static serializeBinaryToWriter(message: IdRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): IdRequest;
  static deserializeBinaryFromReader(message: IdRequest, reader: jspb.BinaryReader): IdRequest;
}

export namespace IdRequest {
  export type AsObject = {
    id: number;
  };
}

export class UserLogsResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: UserLogsResponse.AsObject);
  getItemsList(): Array<UserLogsResponse.Item>;
  setItemsList(value: Array<UserLogsResponse.Item>): UserLogsResponse;
  clearItemsList(): UserLogsResponse;
  addItems(value?: UserLogsResponse.Item, index?: number): UserLogsResponse.Item;

  getPagination(): Pagination | undefined;
  setPagination(value?: Pagination): UserLogsResponse;
  hasPagination(): boolean;
  clearPagination(): UserLogsResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserLogsResponse.AsObject;
  static toObject(includeInstance: boolean, msg: UserLogsResponse): UserLogsResponse.AsObject;
  static serializeBinaryToWriter(message: UserLogsResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserLogsResponse;
  static deserializeBinaryFromReader(message: UserLogsResponse, reader: jspb.BinaryReader): UserLogsResponse;
}

export namespace UserLogsResponse {
  export type AsObject = {
    itemsList: Array<UserLogsResponse.Item.AsObject>;
    pagination?: Pagination.AsObject;
  };

  export class Item extends jspb.Message {
    constructor();
    constructor(opt_data?: Item.AsObject);
    getId(): number;
    setId(value: number): Item;

    getPlugin(): string;
    setPlugin(value: string): Item;

    getIp(): string;
    setIp(value: string): Item;

    getMessage(): string;
    setMessage(value: string): Item;

    getCreatedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setCreatedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasCreatedAt(): boolean;
    clearCreatedAt(): Item;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Item.AsObject;
    static toObject(includeInstance: boolean, msg: Item): Item.AsObject;
    static serializeBinaryToWriter(message: Item, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Item;
    static deserializeBinaryFromReader(message: Item, reader: jspb.BinaryReader): Item;
  }

  export namespace Item {
    export type AsObject = {
      id: number;
      plugin: string;
      ip: string;
      message: string;
      createdAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    };

    export enum Level {
      DEBUG = 0,
      INFO = 1,
      WARN = 2,
      ERROR = 3,
      FAIL = 4,
    }
  }

}

export class UserIndexResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: UserIndexResponse.AsObject);
  getItemsList(): Array<UserIndexResponse.Item>;
  setItemsList(value: Array<UserIndexResponse.Item>): UserIndexResponse;
  clearItemsList(): UserIndexResponse;
  addItems(value?: UserIndexResponse.Item, index?: number): UserIndexResponse.Item;

  getPagination(): Pagination | undefined;
  setPagination(value?: Pagination): UserIndexResponse;
  hasPagination(): boolean;
  clearPagination(): UserIndexResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserIndexResponse.AsObject;
  static toObject(includeInstance: boolean, msg: UserIndexResponse): UserIndexResponse.AsObject;
  static serializeBinaryToWriter(message: UserIndexResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserIndexResponse;
  static deserializeBinaryFromReader(message: UserIndexResponse, reader: jspb.BinaryReader): UserIndexResponse;
}

export namespace UserIndexResponse {
  export type AsObject = {
    itemsList: Array<UserIndexResponse.Item.AsObject>;
    pagination?: Pagination.AsObject;
  };

  export class Item extends jspb.Message {
    constructor();
    constructor(opt_data?: Item.AsObject);
    getId(): number;
    setId(value: number): Item;

    getSn(): string;
    setSn(value: string): Item;

    getName(): string;
    setName(value: string): Item;

    getAvatar(): string;
    setAvatar(value: string): Item;
    hasAvatar(): boolean;
    clearAvatar(): Item;

    getLang(): string;
    setLang(value: string): Item;

    getTimezone(): string;
    setTimezone(value: string): Item;

    getSignInCount(): number;
    setSignInCount(value: number): Item;

    getCurrentSignInIp(): string;
    setCurrentSignInIp(value: string): Item;
    hasCurrentSignInIp(): boolean;
    clearCurrentSignInIp(): Item;

    getCurrentSignInAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setCurrentSignInAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasCurrentSignInAt(): boolean;
    clearCurrentSignInAt(): Item;

    getLastSignInIp(): string;
    setLastSignInIp(value: string): Item;
    hasLastSignInIp(): boolean;
    clearLastSignInIp(): Item;

    getLastSignInAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setLastSignInAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasLastSignInAt(): boolean;
    clearLastSignInAt(): Item;

    getLockedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setLockedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasLockedAt(): boolean;
    clearLockedAt(): Item;

    getDeletedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setDeletedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasDeletedAt(): boolean;
    clearDeletedAt(): Item;

    getUpdatedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setUpdatedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasUpdatedAt(): boolean;
    clearUpdatedAt(): Item;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Item.AsObject;
    static toObject(includeInstance: boolean, msg: Item): Item.AsObject;
    static serializeBinaryToWriter(message: Item, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Item;
    static deserializeBinaryFromReader(message: Item, reader: jspb.BinaryReader): Item;
  }

  export namespace Item {
    export type AsObject = {
      id: number;
      sn: string;
      name: string;
      avatar?: string;
      lang: string;
      timezone: string;
      signInCount: number;
      currentSignInIp?: string;
      currentSignInAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      lastSignInIp?: string;
      lastSignInAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      lockedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      deletedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      updatedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    };

    export class TokenPayload extends jspb.Message {
      constructor();
      constructor(opt_data?: TokenPayload.AsObject);
      getType(): UserIndexResponse.Item.Type;
      setType(value: UserIndexResponse.Item.Type): TokenPayload;

      serializeBinary(): Uint8Array;
      toObject(includeInstance?: boolean): TokenPayload.AsObject;
      static toObject(includeInstance: boolean, msg: TokenPayload): TokenPayload.AsObject;
      static serializeBinaryToWriter(message: TokenPayload, writer: jspb.BinaryWriter): void;
      static deserializeBinary(bytes: Uint8Array): TokenPayload;
      static deserializeBinaryFromReader(message: TokenPayload, reader: jspb.BinaryReader): TokenPayload;
    }

    export namespace TokenPayload {
      export type AsObject = {
        type: UserIndexResponse.Item.Type;
      };
    }


    export class Oauth2State extends jspb.Message {
      constructor();
      constructor(opt_data?: Oauth2State.AsObject);
      getType(): UserIndexResponse.Item.Oauth2State.Type;
      setType(value: UserIndexResponse.Item.Oauth2State.Type): Oauth2State;

      getSn(): string;
      setSn(value: string): Oauth2State;
      hasSn(): boolean;
      clearSn(): Oauth2State;

      serializeBinary(): Uint8Array;
      toObject(includeInstance?: boolean): Oauth2State.AsObject;
      static toObject(includeInstance: boolean, msg: Oauth2State): Oauth2State.AsObject;
      static serializeBinaryToWriter(message: Oauth2State, writer: jspb.BinaryWriter): void;
      static deserializeBinary(bytes: Uint8Array): Oauth2State;
      static deserializeBinaryFromReader(message: Oauth2State, reader: jspb.BinaryReader): Oauth2State;
    }

    export namespace Oauth2State {
      export type AsObject = {
        type: UserIndexResponse.Item.Oauth2State.Type;
        sn?: string;
      };

      export enum Type {
        GOOGLE = 0,
        WECHAT = 1,
        FACEBOOK = 2,
      }

      export enum SnCase {
        _SN_NOT_SET = 0,
        SN = 2,
      }
    }


    export enum Type {
      EMAIL = 0,
      SMS = 1,
      GOOGLE_OAUTH2 = 11,
      WECHAT_OAUTH2 = 12,
      WECHAT_MINI_PROGRAM = 13,
      FACEBOOK_OAUTH2 = 14,
    }

    export enum AvatarCase {
      _AVATAR_NOT_SET = 0,
      AVATAR = 4,
    }

    export enum CurrentSignInIpCase {
      _CURRENT_SIGN_IN_IP_NOT_SET = 0,
      CURRENT_SIGN_IN_IP = 12,
    }

    export enum CurrentSignInAtCase {
      _CURRENT_SIGN_IN_AT_NOT_SET = 0,
      CURRENT_SIGN_IN_AT = 13,
    }

    export enum LastSignInIpCase {
      _LAST_SIGN_IN_IP_NOT_SET = 0,
      LAST_SIGN_IN_IP = 14,
    }

    export enum LastSignInAtCase {
      _LAST_SIGN_IN_AT_NOT_SET = 0,
      LAST_SIGN_IN_AT = 15,
    }

    export enum LockedAtCase {
      _LOCKED_AT_NOT_SET = 0,
      LOCKED_AT = 97,
    }

    export enum DeletedAtCase {
      _DELETED_AT_NOT_SET = 0,
      DELETED_AT = 98,
    }
  }

}

export class UserSetProfileRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserSetProfileRequest.AsObject);
  getId(): number;
  setId(value: number): UserSetProfileRequest;

  getName(): string;
  setName(value: string): UserSetProfileRequest;

  getAvatar(): string;
  setAvatar(value: string): UserSetProfileRequest;

  getLang(): string;
  setLang(value: string): UserSetProfileRequest;

  getTimezone(): string;
  setTimezone(value: string): UserSetProfileRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserSetProfileRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserSetProfileRequest): UserSetProfileRequest.AsObject;
  static serializeBinaryToWriter(message: UserSetProfileRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserSetProfileRequest;
  static deserializeBinaryFromReader(message: UserSetProfileRequest, reader: jspb.BinaryReader): UserSetProfileRequest;
}

export namespace UserSetProfileRequest {
  export type AsObject = {
    id: number;
    name: string;
    avatar: string;
    lang: string;
    timezone: string;
  };
}

export class UserByEmailSetPasswordRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailSetPasswordRequest.AsObject);
  getId(): number;
  setId(value: number): UserByEmailSetPasswordRequest;

  getPassword(): string;
  setPassword(value: string): UserByEmailSetPasswordRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailSetPasswordRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailSetPasswordRequest): UserByEmailSetPasswordRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailSetPasswordRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailSetPasswordRequest;
  static deserializeBinaryFromReader(message: UserByEmailSetPasswordRequest, reader: jspb.BinaryReader): UserByEmailSetPasswordRequest;
}

export namespace UserByEmailSetPasswordRequest {
  export type AsObject = {
    id: number;
    password: string;
  };
}

export class UserByEmailIndexResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailIndexResponse.AsObject);
  getItemsList(): Array<UserByEmailIndexResponse.Item>;
  setItemsList(value: Array<UserByEmailIndexResponse.Item>): UserByEmailIndexResponse;
  clearItemsList(): UserByEmailIndexResponse;
  addItems(value?: UserByEmailIndexResponse.Item, index?: number): UserByEmailIndexResponse.Item;

  getPagination(): Pagination | undefined;
  setPagination(value?: Pagination): UserByEmailIndexResponse;
  hasPagination(): boolean;
  clearPagination(): UserByEmailIndexResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailIndexResponse.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailIndexResponse): UserByEmailIndexResponse.AsObject;
  static serializeBinaryToWriter(message: UserByEmailIndexResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailIndexResponse;
  static deserializeBinaryFromReader(message: UserByEmailIndexResponse, reader: jspb.BinaryReader): UserByEmailIndexResponse;
}

export namespace UserByEmailIndexResponse {
  export type AsObject = {
    itemsList: Array<UserByEmailIndexResponse.Item.AsObject>;
    pagination?: Pagination.AsObject;
  };

  export class Item extends jspb.Message {
    constructor();
    constructor(opt_data?: Item.AsObject);
    getId(): number;
    setId(value: number): Item;

    getSn(): string;
    setSn(value: string): Item;

    getEmail(): string;
    setEmail(value: string): Item;

    getName(): string;
    setName(value: string): Item;

    getAvatar(): string;
    setAvatar(value: string): Item;

    getItem(): UserIndexResponse.Item | undefined;
    setItem(value?: UserIndexResponse.Item): Item;
    hasItem(): boolean;
    clearItem(): Item;

    getConfirmedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setConfirmedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasConfirmedAt(): boolean;
    clearConfirmedAt(): Item;

    getLockedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setLockedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasLockedAt(): boolean;
    clearLockedAt(): Item;

    getDeletedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setDeletedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasDeletedAt(): boolean;
    clearDeletedAt(): Item;

    getUpdatedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setUpdatedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasUpdatedAt(): boolean;
    clearUpdatedAt(): Item;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Item.AsObject;
    static toObject(includeInstance: boolean, msg: Item): Item.AsObject;
    static serializeBinaryToWriter(message: Item, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Item;
    static deserializeBinaryFromReader(message: Item, reader: jspb.BinaryReader): Item;
  }

  export namespace Item {
    export type AsObject = {
      id: number;
      sn: string;
      email: string;
      name: string;
      avatar: string;
      item?: UserIndexResponse.Item.AsObject;
      confirmedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      lockedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      deletedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
      updatedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    };

    export enum ConfirmedAtCase {
      _CONFIRMED_AT_NOT_SET = 0,
      CONFIRMED_AT = 11,
    }

    export enum LockedAtCase {
      _LOCKED_AT_NOT_SET = 0,
      LOCKED_AT = 12,
    }

    export enum DeletedAtCase {
      _DELETED_AT_NOT_SET = 0,
      DELETED_AT = 13,
    }
  }

}

export class UserByEmailSignUpRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailSignUpRequest.AsObject);
  getEmail(): string;
  setEmail(value: string): UserByEmailSignUpRequest;

  getName(): string;
  setName(value: string): UserByEmailSignUpRequest;

  getPassword(): string;
  setPassword(value: string): UserByEmailSignUpRequest;

  getLang(): string;
  setLang(value: string): UserByEmailSignUpRequest;

  getTimezone(): string;
  setTimezone(value: string): UserByEmailSignUpRequest;

  getHome(): string;
  setHome(value: string): UserByEmailSignUpRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailSignUpRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailSignUpRequest): UserByEmailSignUpRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailSignUpRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailSignUpRequest;
  static deserializeBinaryFromReader(message: UserByEmailSignUpRequest, reader: jspb.BinaryReader): UserByEmailSignUpRequest;
}

export namespace UserByEmailSignUpRequest {
  export type AsObject = {
    email: string;
    name: string;
    password: string;
    lang: string;
    timezone: string;
    home: string;
  };
}

export class UserByEmailChangePasswordRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailChangePasswordRequest.AsObject);
  getCurrentpassword(): string;
  setCurrentpassword(value: string): UserByEmailChangePasswordRequest;

  getNewpassword(): string;
  setNewpassword(value: string): UserByEmailChangePasswordRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailChangePasswordRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailChangePasswordRequest): UserByEmailChangePasswordRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailChangePasswordRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailChangePasswordRequest;
  static deserializeBinaryFromReader(message: UserByEmailChangePasswordRequest, reader: jspb.BinaryReader): UserByEmailChangePasswordRequest;
}

export namespace UserByEmailChangePasswordRequest {
  export type AsObject = {
    currentpassword: string;
    newpassword: string;
  };
}

export class UserByEmailSignInRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailSignInRequest.AsObject);
  getEmail(): string;
  setEmail(value: string): UserByEmailSignInRequest;

  getPassword(): string;
  setPassword(value: string): UserByEmailSignInRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailSignInRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailSignInRequest): UserByEmailSignInRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailSignInRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailSignInRequest;
  static deserializeBinaryFromReader(message: UserByEmailSignInRequest, reader: jspb.BinaryReader): UserByEmailSignInRequest;
}

export namespace UserByEmailSignInRequest {
  export type AsObject = {
    email: string;
    password: string;
  };
}

export class UserSignInResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: UserSignInResponse.AsObject);
  getToken(): string;
  setToken(value: string): UserSignInResponse;

  getSn(): string;
  setSn(value: string): UserSignInResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserSignInResponse.AsObject;
  static toObject(includeInstance: boolean, msg: UserSignInResponse): UserSignInResponse.AsObject;
  static serializeBinaryToWriter(message: UserSignInResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserSignInResponse;
  static deserializeBinaryFromReader(message: UserSignInResponse, reader: jspb.BinaryReader): UserSignInResponse;
}

export namespace UserSignInResponse {
  export type AsObject = {
    token: string;
    sn: string;
  };
}

export class UserByEmailRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailRequest.AsObject);
  getEmail(): string;
  setEmail(value: string): UserByEmailRequest;

  getHome(): string;
  setHome(value: string): UserByEmailRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailRequest): UserByEmailRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailRequest;
  static deserializeBinaryFromReader(message: UserByEmailRequest, reader: jspb.BinaryReader): UserByEmailRequest;
}

export namespace UserByEmailRequest {
  export type AsObject = {
    email: string;
    home: string;
  };
}

export class UserByEmailTokenRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailTokenRequest.AsObject);
  getToken(): string;
  setToken(value: string): UserByEmailTokenRequest;

  getHome(): string;
  setHome(value: string): UserByEmailTokenRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailTokenRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailTokenRequest): UserByEmailTokenRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailTokenRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailTokenRequest;
  static deserializeBinaryFromReader(message: UserByEmailTokenRequest, reader: jspb.BinaryReader): UserByEmailTokenRequest;
}

export namespace UserByEmailTokenRequest {
  export type AsObject = {
    token: string;
    home: string;
  };
}

export class UserByEmailResetPasswordRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: UserByEmailResetPasswordRequest.AsObject);
  getToken(): string;
  setToken(value: string): UserByEmailResetPasswordRequest;

  getHome(): string;
  setHome(value: string): UserByEmailResetPasswordRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): UserByEmailResetPasswordRequest.AsObject;
  static toObject(includeInstance: boolean, msg: UserByEmailResetPasswordRequest): UserByEmailResetPasswordRequest.AsObject;
  static serializeBinaryToWriter(message: UserByEmailResetPasswordRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): UserByEmailResetPasswordRequest;
  static deserializeBinaryFromReader(message: UserByEmailResetPasswordRequest, reader: jspb.BinaryReader): UserByEmailResetPasswordRequest;
}

export namespace UserByEmailResetPasswordRequest {
  export type AsObject = {
    token: string;
    home: string;
  };
}

export class CommentIndexResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: CommentIndexResponse.AsObject);
  getItemsList(): Array<CommentIndexResponse.Item>;
  setItemsList(value: Array<CommentIndexResponse.Item>): CommentIndexResponse;
  clearItemsList(): CommentIndexResponse;
  addItems(value?: CommentIndexResponse.Item, index?: number): CommentIndexResponse.Item;

  getPagination(): Pagination | undefined;
  setPagination(value?: Pagination): CommentIndexResponse;
  hasPagination(): boolean;
  clearPagination(): CommentIndexResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): CommentIndexResponse.AsObject;
  static toObject(includeInstance: boolean, msg: CommentIndexResponse): CommentIndexResponse.AsObject;
  static serializeBinaryToWriter(message: CommentIndexResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): CommentIndexResponse;
  static deserializeBinaryFromReader(message: CommentIndexResponse, reader: jspb.BinaryReader): CommentIndexResponse;
}

export namespace CommentIndexResponse {
  export type AsObject = {
    itemsList: Array<CommentIndexResponse.Item.AsObject>;
    pagination?: Pagination.AsObject;
  };

  export class Item extends jspb.Message {
    constructor();
    constructor(opt_data?: Item.AsObject);
    getId(): number;
    setId(value: number): Item;

    getAuthor(): Author | undefined;
    setAuthor(value?: Author): Item;
    hasAuthor(): boolean;
    clearAuthor(): Item;

    getContent(): Content | undefined;
    setContent(value?: Content): Item;
    hasContent(): boolean;
    clearContent(): Item;

    getUpdatedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
    setUpdatedAt(value?: google_protobuf_timestamp_pb.Timestamp): Item;
    hasUpdatedAt(): boolean;
    clearUpdatedAt(): Item;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Item.AsObject;
    static toObject(includeInstance: boolean, msg: Item): Item.AsObject;
    static serializeBinaryToWriter(message: Item, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Item;
    static deserializeBinaryFromReader(message: Item, reader: jspb.BinaryReader): Item;
  }

  export namespace Item {
    export type AsObject = {
      id: number;
      author?: Author.AsObject;
      content?: Content.AsObject;
      updatedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    };
  }

}

export class LocaleSetRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: LocaleSetRequest.AsObject);
  getLang(): string;
  setLang(value: string): LocaleSetRequest;

  getCode(): string;
  setCode(value: string): LocaleSetRequest;

  getMessage(): string;
  setMessage(value: string): LocaleSetRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): LocaleSetRequest.AsObject;
  static toObject(includeInstance: boolean, msg: LocaleSetRequest): LocaleSetRequest.AsObject;
  static serializeBinaryToWriter(message: LocaleSetRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): LocaleSetRequest;
  static deserializeBinaryFromReader(message: LocaleSetRequest, reader: jspb.BinaryReader): LocaleSetRequest;
}

export namespace LocaleSetRequest {
  export type AsObject = {
    lang: string;
    code: string;
    message: string;
  };
}

export class LocaleIndexResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: LocaleIndexResponse.AsObject);
  getItemsList(): Array<LocaleIndexResponse.Item>;
  setItemsList(value: Array<LocaleIndexResponse.Item>): LocaleIndexResponse;
  clearItemsList(): LocaleIndexResponse;
  addItems(value?: LocaleIndexResponse.Item, index?: number): LocaleIndexResponse.Item;

  getPagination(): Pagination | undefined;
  setPagination(value?: Pagination): LocaleIndexResponse;
  hasPagination(): boolean;
  clearPagination(): LocaleIndexResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): LocaleIndexResponse.AsObject;
  static toObject(includeInstance: boolean, msg: LocaleIndexResponse): LocaleIndexResponse.AsObject;
  static serializeBinaryToWriter(message: LocaleIndexResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): LocaleIndexResponse;
  static deserializeBinaryFromReader(message: LocaleIndexResponse, reader: jspb.BinaryReader): LocaleIndexResponse;
}

export namespace LocaleIndexResponse {
  export type AsObject = {
    itemsList: Array<LocaleIndexResponse.Item.AsObject>;
    pagination?: Pagination.AsObject;
  };

  export class Item extends jspb.Message {
    constructor();
    constructor(opt_data?: Item.AsObject);
    getId(): number;
    setId(value: number): Item;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Item.AsObject;
    static toObject(includeInstance: boolean, msg: Item): Item.AsObject;
    static serializeBinaryToWriter(message: Item, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Item;
    static deserializeBinaryFromReader(message: Item, reader: jspb.BinaryReader): Item;
  }

  export namespace Item {
    export type AsObject = {
      id: number;
    };
  }

}

export class LocaleByLangRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: LocaleByLangRequest.AsObject);
  getLang(): string;
  setLang(value: string): LocaleByLangRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): LocaleByLangRequest.AsObject;
  static toObject(includeInstance: boolean, msg: LocaleByLangRequest): LocaleByLangRequest.AsObject;
  static serializeBinaryToWriter(message: LocaleByLangRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): LocaleByLangRequest;
  static deserializeBinaryFromReader(message: LocaleByLangRequest, reader: jspb.BinaryReader): LocaleByLangRequest;
}

export namespace LocaleByLangRequest {
  export type AsObject = {
    lang: string;
  };
}

export class LocaleByLangResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: LocaleByLangResponse.AsObject);
  getItemsList(): Array<LocaleIndexResponse.Item>;
  setItemsList(value: Array<LocaleIndexResponse.Item>): LocaleByLangResponse;
  clearItemsList(): LocaleByLangResponse;
  addItems(value?: LocaleIndexResponse.Item, index?: number): LocaleIndexResponse.Item;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): LocaleByLangResponse.AsObject;
  static toObject(includeInstance: boolean, msg: LocaleByLangResponse): LocaleByLangResponse.AsObject;
  static serializeBinaryToWriter(message: LocaleByLangResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): LocaleByLangResponse;
  static deserializeBinaryFromReader(message: LocaleByLangResponse, reader: jspb.BinaryReader): LocaleByLangResponse;
}

export namespace LocaleByLangResponse {
  export type AsObject = {
    itemsList: Array<LocaleIndexResponse.Item.AsObject>;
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

export class TexLiveTask extends jspb.Message {
  constructor();
  constructor(opt_data?: TexLiveTask.AsObject);
  getEntry(): string;
  setEntry(value: string): TexLiveTask;

  getClass(): TexLiveTask.Class;
  setClass(value: TexLiveTask.Class): TexLiveTask;

  getFilesMap(): jspb.Map<string, Uint8Array | string>;
  clearFilesMap(): TexLiveTask;

  getOutput(): string;
  setOutput(value: string): TexLiveTask;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): TexLiveTask.AsObject;
  static toObject(includeInstance: boolean, msg: TexLiveTask): TexLiveTask.AsObject;
  static serializeBinaryToWriter(message: TexLiveTask, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): TexLiveTask;
  static deserializeBinaryFromReader(message: TexLiveTask, reader: jspb.BinaryReader): TexLiveTask;
}

export namespace TexLiveTask {
  export type AsObject = {
    entry: string;
    pb_class: TexLiveTask.Class;
    filesMap: Array<[string, Uint8Array | string]>;
    output: string;
  };

  export enum Class {
    ARTICLE = 0,
    REPORT = 1,
    BOOK = 2,
    LETTER = 3,
    BEAMER = 4,
  }
}

export class SmsTask extends jspb.Message {
  constructor();
  constructor(opt_data?: SmsTask.AsObject);
  getFrom(): string;
  setFrom(value: string): SmsTask;

  getToList(): Array<string>;
  setToList(value: Array<string>): SmsTask;
  clearToList(): SmsTask;
  addTo(value: string, index?: number): SmsTask;

  getBody(): string;
  setBody(value: string): SmsTask;

  getStatusCallback(): string;
  setStatusCallback(value: string): SmsTask;
  hasStatusCallback(): boolean;
  clearStatusCallback(): SmsTask;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): SmsTask.AsObject;
  static toObject(includeInstance: boolean, msg: SmsTask): SmsTask.AsObject;
  static serializeBinaryToWriter(message: SmsTask, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): SmsTask;
  static deserializeBinaryFromReader(message: SmsTask, reader: jspb.BinaryReader): SmsTask;
}

export namespace SmsTask {
  export type AsObject = {
    from: string;
    toList: Array<string>;
    body: string;
    statusCallback?: string;
  };

  export enum StatusCallbackCase {
    _STATUS_CALLBACK_NOT_SET = 0,
    STATUS_CALLBACK = 8,
  }
}

export class EmailTask extends jspb.Message {
  constructor();
  constructor(opt_data?: EmailTask.AsObject);
  getToList(): Array<EmailTask.Address>;
  setToList(value: Array<EmailTask.Address>): EmailTask;
  clearToList(): EmailTask;
  addTo(value?: EmailTask.Address, index?: number): EmailTask.Address;

  getReplyTo(): EmailTask.Address | undefined;
  setReplyTo(value?: EmailTask.Address): EmailTask;
  hasReplyTo(): boolean;
  clearReplyTo(): EmailTask;

  getCcList(): Array<EmailTask.Address>;
  setCcList(value: Array<EmailTask.Address>): EmailTask;
  clearCcList(): EmailTask;
  addCc(value?: EmailTask.Address, index?: number): EmailTask.Address;

  getBccList(): Array<EmailTask.Address>;
  setBccList(value: Array<EmailTask.Address>): EmailTask;
  clearBccList(): EmailTask;
  addBcc(value?: EmailTask.Address, index?: number): EmailTask.Address;

  getSubject(): string;
  setSubject(value: string): EmailTask;

  getBody(): EmailTask.Body | undefined;
  setBody(value?: EmailTask.Body): EmailTask;
  hasBody(): boolean;
  clearBody(): EmailTask;

  getAttachmentsList(): Array<EmailTask.Attachment>;
  setAttachmentsList(value: Array<EmailTask.Attachment>): EmailTask;
  clearAttachmentsList(): EmailTask;
  addAttachments(value?: EmailTask.Attachment, index?: number): EmailTask.Attachment;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): EmailTask.AsObject;
  static toObject(includeInstance: boolean, msg: EmailTask): EmailTask.AsObject;
  static serializeBinaryToWriter(message: EmailTask, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): EmailTask;
  static deserializeBinaryFromReader(message: EmailTask, reader: jspb.BinaryReader): EmailTask;
}

export namespace EmailTask {
  export type AsObject = {
    toList: Array<EmailTask.Address.AsObject>;
    replyTo?: EmailTask.Address.AsObject;
    ccList: Array<EmailTask.Address.AsObject>;
    bccList: Array<EmailTask.Address.AsObject>;
    subject: string;
    body?: EmailTask.Body.AsObject;
    attachmentsList: Array<EmailTask.Attachment.AsObject>;
  };

  export class Address extends jspb.Message {
    constructor();
    constructor(opt_data?: Address.AsObject);
    getName(): string;
    setName(value: string): Address;
    hasName(): boolean;
    clearName(): Address;

    getEmail(): string;
    setEmail(value: string): Address;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Address.AsObject;
    static toObject(includeInstance: boolean, msg: Address): Address.AsObject;
    static serializeBinaryToWriter(message: Address, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Address;
    static deserializeBinaryFromReader(message: Address, reader: jspb.BinaryReader): Address;
  }

  export namespace Address {
    export type AsObject = {
      name?: string;
      email: string;
    };

    export enum NameCase {
      _NAME_NOT_SET = 0,
      NAME = 1,
    }
  }


  export class Body extends jspb.Message {
    constructor();
    constructor(opt_data?: Body.AsObject);
    getHtml(): EmailTask.Html;
    setHtml(value: EmailTask.Html): Body;
    hasHtml(): boolean;
    clearHtml(): Body;

    getContent(): string;
    setContent(value: string): Body;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Body.AsObject;
    static toObject(includeInstance: boolean, msg: Body): Body.AsObject;
    static serializeBinaryToWriter(message: Body, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Body;
    static deserializeBinaryFromReader(message: Body, reader: jspb.BinaryReader): Body;
  }

  export namespace Body {
    export type AsObject = {
      html?: EmailTask.Html;
      content: string;
    };

    export enum HtmlCase {
      _HTML_NOT_SET = 0,
      HTML = 1,
    }
  }


  export class Attachment extends jspb.Message {
    constructor();
    constructor(opt_data?: Attachment.AsObject);
    getInlineId(): string;
    setInlineId(value: string): Attachment;
    hasInlineId(): boolean;
    clearInlineId(): Attachment;

    getName(): string;
    setName(value: string): Attachment;

    getContentType(): string;
    setContentType(value: string): Attachment;

    getContent(): Uint8Array | string;
    getContent_asU8(): Uint8Array;
    getContent_asB64(): string;
    setContent(value: Uint8Array | string): Attachment;

    serializeBinary(): Uint8Array;
    toObject(includeInstance?: boolean): Attachment.AsObject;
    static toObject(includeInstance: boolean, msg: Attachment): Attachment.AsObject;
    static serializeBinaryToWriter(message: Attachment, writer: jspb.BinaryWriter): void;
    static deserializeBinary(bytes: Uint8Array): Attachment;
    static deserializeBinaryFromReader(message: Attachment, reader: jspb.BinaryReader): Attachment;
  }

  export namespace Attachment {
    export type AsObject = {
      inlineId?: string;
      name: string;
      contentType: string;
      content: Uint8Array | string;
    };

    export enum InlineIdCase {
      _INLINE_ID_NOT_SET = 0,
      INLINE_ID = 1,
    }
  }


  export enum Html {
    NONE = 0,
    FOUNDATION = 1,
  }

  export enum ReplyToCase {
    _REPLY_TO_NOT_SET = 0,
    REPLY_TO = 2,
  }
}

export class CupsTask extends jspb.Message {
  constructor();
  constructor(opt_data?: CupsTask.AsObject);
  getName(): string;
  setName(value: string): CupsTask;

  getDocument(): Uint8Array | string;
  getDocument_asU8(): Uint8Array;
  getDocument_asB64(): string;
  setDocument(value: Uint8Array | string): CupsTask;

  getNumberUp(): number;
  setNumberUp(value: number): CupsTask;

  getCopies(): number;
  setCopies(value: number): CupsTask;

  getJobSheet(): CupsTask.JobSheet;
  setJobSheet(value: CupsTask.JobSheet): CupsTask;

  getMedia(): CupsTask.Media;
  setMedia(value: CupsTask.Media): CupsTask;

  getOrientation(): CupsTask.Orientation;
  setOrientation(value: CupsTask.Orientation): CupsTask;

  getQuality(): CupsTask.Quality;
  setQuality(value: CupsTask.Quality): CupsTask;

  getSides(): CupsTask.Sides;
  setSides(value: CupsTask.Sides): CupsTask;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): CupsTask.AsObject;
  static toObject(includeInstance: boolean, msg: CupsTask): CupsTask.AsObject;
  static serializeBinaryToWriter(message: CupsTask, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): CupsTask;
  static deserializeBinaryFromReader(message: CupsTask, reader: jspb.BinaryReader): CupsTask;
}

export namespace CupsTask {
  export type AsObject = {
    name: string;
    document: Uint8Array | string;
    numberUp: number;
    copies: number;
    jobSheet: CupsTask.JobSheet;
    media: CupsTask.Media;
    orientation: CupsTask.Orientation;
    quality: CupsTask.Quality;
    sides: CupsTask.Sides;
  };

  export enum JobSheet {
    STANDARD = 0,
    UNCLASSIFIED = 1,
    CLASSIFIED = 2,
    CONFIDENTIAL = 3,
    SECRET = 4,
    TOP_SECRET = 5,
  }

  export enum Media {
    A4 = 0,
    A3 = 2,
    LETTER = 3,
  }

  export enum Orientation {
    LABDSCAPE_COUNTER_CLOCKWISE90 = 0,
    LABDSCAPE_CLOCKWISE90 = 1,
    REVERSE_PORTRAIT = 2,
  }

  export enum Quality {
    DRAFT = 0,
    NORMAL = 1,
    BEST = 2,
  }

  export enum Sides {
    ONE = 0,
    TWO_LONG = 1,
    TWO_SHORT = 2,
  }
}

