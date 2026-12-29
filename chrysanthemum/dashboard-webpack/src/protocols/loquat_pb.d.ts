import * as jspb from 'google-protobuf'

import * as google_protobuf_empty_pb from 'google-protobuf/google/protobuf/empty_pb'; // proto import: "google/protobuf/empty.proto"
import * as google_protobuf_timestamp_pb from 'google-protobuf/google/protobuf/timestamp_pb'; // proto import: "google/protobuf/timestamp.proto"


export class AeadEncryptRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: AeadEncryptRequest.AsObject);
  getPlain(): Uint8Array | string;
  getPlain_asU8(): Uint8Array;
  getPlain_asB64(): string;
  setPlain(value: Uint8Array | string): AeadEncryptRequest;

  getAssociatedData(): Uint8Array | string;
  getAssociatedData_asU8(): Uint8Array;
  getAssociatedData_asB64(): string;
  setAssociatedData(value: Uint8Array | string): AeadEncryptRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): AeadEncryptRequest.AsObject;
  static toObject(includeInstance: boolean, msg: AeadEncryptRequest): AeadEncryptRequest.AsObject;
  static serializeBinaryToWriter(message: AeadEncryptRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): AeadEncryptRequest;
  static deserializeBinaryFromReader(message: AeadEncryptRequest, reader: jspb.BinaryReader): AeadEncryptRequest;
}

export namespace AeadEncryptRequest {
  export type AsObject = {
    plain: Uint8Array | string;
    associatedData: Uint8Array | string;
  };
}

export class AeadEncryptResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: AeadEncryptResponse.AsObject);
  getCipher(): Uint8Array | string;
  getCipher_asU8(): Uint8Array;
  getCipher_asB64(): string;
  setCipher(value: Uint8Array | string): AeadEncryptResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): AeadEncryptResponse.AsObject;
  static toObject(includeInstance: boolean, msg: AeadEncryptResponse): AeadEncryptResponse.AsObject;
  static serializeBinaryToWriter(message: AeadEncryptResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): AeadEncryptResponse;
  static deserializeBinaryFromReader(message: AeadEncryptResponse, reader: jspb.BinaryReader): AeadEncryptResponse;
}

export namespace AeadEncryptResponse {
  export type AsObject = {
    cipher: Uint8Array | string;
  };
}

export class AeadDecryptRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: AeadDecryptRequest.AsObject);
  getCipher(): Uint8Array | string;
  getCipher_asU8(): Uint8Array;
  getCipher_asB64(): string;
  setCipher(value: Uint8Array | string): AeadDecryptRequest;

  getAssociatedData(): Uint8Array | string;
  getAssociatedData_asU8(): Uint8Array;
  getAssociatedData_asB64(): string;
  setAssociatedData(value: Uint8Array | string): AeadDecryptRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): AeadDecryptRequest.AsObject;
  static toObject(includeInstance: boolean, msg: AeadDecryptRequest): AeadDecryptRequest.AsObject;
  static serializeBinaryToWriter(message: AeadDecryptRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): AeadDecryptRequest;
  static deserializeBinaryFromReader(message: AeadDecryptRequest, reader: jspb.BinaryReader): AeadDecryptRequest;
}

export namespace AeadDecryptRequest {
  export type AsObject = {
    cipher: Uint8Array | string;
    associatedData: Uint8Array | string;
  };
}

export class AeadDecryptResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: AeadDecryptResponse.AsObject);
  getPlain(): Uint8Array | string;
  getPlain_asU8(): Uint8Array;
  getPlain_asB64(): string;
  setPlain(value: Uint8Array | string): AeadDecryptResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): AeadDecryptResponse.AsObject;
  static toObject(includeInstance: boolean, msg: AeadDecryptResponse): AeadDecryptResponse.AsObject;
  static serializeBinaryToWriter(message: AeadDecryptResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): AeadDecryptResponse;
  static deserializeBinaryFromReader(message: AeadDecryptResponse, reader: jspb.BinaryReader): AeadDecryptResponse;
}

export namespace AeadDecryptResponse {
  export type AsObject = {
    plain: Uint8Array | string;
  };
}

export class JwtComputeRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: JwtComputeRequest.AsObject);
  getJwtId(): string;
  setJwtId(value: string): JwtComputeRequest;
  hasJwtId(): boolean;
  clearJwtId(): JwtComputeRequest;

  getKeyId(): string;
  setKeyId(value: string): JwtComputeRequest;
  hasKeyId(): boolean;
  clearKeyId(): JwtComputeRequest;

  getIssuer(): string;
  setIssuer(value: string): JwtComputeRequest;

  getSubject(): string;
  setSubject(value: string): JwtComputeRequest;

  getAudiencesList(): Array<string>;
  setAudiencesList(value: Array<string>): JwtComputeRequest;
  clearAudiencesList(): JwtComputeRequest;
  addAudiences(value: string, index?: number): JwtComputeRequest;

  getIssuedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
  setIssuedAt(value?: google_protobuf_timestamp_pb.Timestamp): JwtComputeRequest;
  hasIssuedAt(): boolean;
  clearIssuedAt(): JwtComputeRequest;

  getNotBefore(): google_protobuf_timestamp_pb.Timestamp | undefined;
  setNotBefore(value?: google_protobuf_timestamp_pb.Timestamp): JwtComputeRequest;
  hasNotBefore(): boolean;
  clearNotBefore(): JwtComputeRequest;

  getExpiredAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
  setExpiredAt(value?: google_protobuf_timestamp_pb.Timestamp): JwtComputeRequest;
  hasExpiredAt(): boolean;
  clearExpiredAt(): JwtComputeRequest;

  getPayload(): string;
  setPayload(value: string): JwtComputeRequest;
  hasPayload(): boolean;
  clearPayload(): JwtComputeRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JwtComputeRequest.AsObject;
  static toObject(includeInstance: boolean, msg: JwtComputeRequest): JwtComputeRequest.AsObject;
  static serializeBinaryToWriter(message: JwtComputeRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JwtComputeRequest;
  static deserializeBinaryFromReader(message: JwtComputeRequest, reader: jspb.BinaryReader): JwtComputeRequest;
}

export namespace JwtComputeRequest {
  export type AsObject = {
    jwtId?: string;
    keyId?: string;
    issuer: string;
    subject: string;
    audiencesList: Array<string>;
    issuedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    notBefore?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    expiredAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    payload?: string;
  };

  export enum JwtIdCase {
    _JWT_ID_NOT_SET = 0,
    JWT_ID = 1,
  }

  export enum KeyIdCase {
    _KEY_ID_NOT_SET = 0,
    KEY_ID = 2,
  }

  export enum PayloadCase {
    _PAYLOAD_NOT_SET = 0,
    PAYLOAD = 9,
  }
}

export class JwtComputeResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: JwtComputeResponse.AsObject);
  getToken(): string;
  setToken(value: string): JwtComputeResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JwtComputeResponse.AsObject;
  static toObject(includeInstance: boolean, msg: JwtComputeResponse): JwtComputeResponse.AsObject;
  static serializeBinaryToWriter(message: JwtComputeResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JwtComputeResponse;
  static deserializeBinaryFromReader(message: JwtComputeResponse, reader: jspb.BinaryReader): JwtComputeResponse;
}

export namespace JwtComputeResponse {
  export type AsObject = {
    token: string;
  };
}

export class JwtVerifyRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: JwtVerifyRequest.AsObject);
  getToken(): string;
  setToken(value: string): JwtVerifyRequest;

  getIssuer(): string;
  setIssuer(value: string): JwtVerifyRequest;

  getAudience(): string;
  setAudience(value: string): JwtVerifyRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JwtVerifyRequest.AsObject;
  static toObject(includeInstance: boolean, msg: JwtVerifyRequest): JwtVerifyRequest.AsObject;
  static serializeBinaryToWriter(message: JwtVerifyRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JwtVerifyRequest;
  static deserializeBinaryFromReader(message: JwtVerifyRequest, reader: jspb.BinaryReader): JwtVerifyRequest;
}

export namespace JwtVerifyRequest {
  export type AsObject = {
    token: string;
    issuer: string;
    audience: string;
  };
}

export class JwtVerifyResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: JwtVerifyResponse.AsObject);
  getSubject(): string;
  setSubject(value: string): JwtVerifyResponse;

  getPayload(): string;
  setPayload(value: string): JwtVerifyResponse;
  hasPayload(): boolean;
  clearPayload(): JwtVerifyResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JwtVerifyResponse.AsObject;
  static toObject(includeInstance: boolean, msg: JwtVerifyResponse): JwtVerifyResponse.AsObject;
  static serializeBinaryToWriter(message: JwtVerifyResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JwtVerifyResponse;
  static deserializeBinaryFromReader(message: JwtVerifyResponse, reader: jspb.BinaryReader): JwtVerifyResponse;
}

export namespace JwtVerifyResponse {
  export type AsObject = {
    subject: string;
    payload?: string;
  };

  export enum PayloadCase {
    _PAYLOAD_NOT_SET = 0,
    PAYLOAD = 2,
  }
}

export class MacComputeRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: MacComputeRequest.AsObject);
  getPlain(): Uint8Array | string;
  getPlain_asU8(): Uint8Array;
  getPlain_asB64(): string;
  setPlain(value: Uint8Array | string): MacComputeRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): MacComputeRequest.AsObject;
  static toObject(includeInstance: boolean, msg: MacComputeRequest): MacComputeRequest.AsObject;
  static serializeBinaryToWriter(message: MacComputeRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): MacComputeRequest;
  static deserializeBinaryFromReader(message: MacComputeRequest, reader: jspb.BinaryReader): MacComputeRequest;
}

export namespace MacComputeRequest {
  export type AsObject = {
    plain: Uint8Array | string;
  };
}

export class MacComputeResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: MacComputeResponse.AsObject);
  getCode(): Uint8Array | string;
  getCode_asU8(): Uint8Array;
  getCode_asB64(): string;
  setCode(value: Uint8Array | string): MacComputeResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): MacComputeResponse.AsObject;
  static toObject(includeInstance: boolean, msg: MacComputeResponse): MacComputeResponse.AsObject;
  static serializeBinaryToWriter(message: MacComputeResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): MacComputeResponse;
  static deserializeBinaryFromReader(message: MacComputeResponse, reader: jspb.BinaryReader): MacComputeResponse;
}

export namespace MacComputeResponse {
  export type AsObject = {
    code: Uint8Array | string;
  };
}

export class MacVerifyRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: MacVerifyRequest.AsObject);
  getPlain(): Uint8Array | string;
  getPlain_asU8(): Uint8Array;
  getPlain_asB64(): string;
  setPlain(value: Uint8Array | string): MacVerifyRequest;

  getCode(): Uint8Array | string;
  getCode_asU8(): Uint8Array;
  getCode_asB64(): string;
  setCode(value: Uint8Array | string): MacVerifyRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): MacVerifyRequest.AsObject;
  static toObject(includeInstance: boolean, msg: MacVerifyRequest): MacVerifyRequest.AsObject;
  static serializeBinaryToWriter(message: MacVerifyRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): MacVerifyRequest;
  static deserializeBinaryFromReader(message: MacVerifyRequest, reader: jspb.BinaryReader): MacVerifyRequest;
}

export namespace MacVerifyRequest {
  export type AsObject = {
    plain: Uint8Array | string;
    code: Uint8Array | string;
  };
}

export class Argon2idComputeRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: Argon2idComputeRequest.AsObject);
  getPassword(): string;
  setPassword(value: string): Argon2idComputeRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Argon2idComputeRequest.AsObject;
  static toObject(includeInstance: boolean, msg: Argon2idComputeRequest): Argon2idComputeRequest.AsObject;
  static serializeBinaryToWriter(message: Argon2idComputeRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Argon2idComputeRequest;
  static deserializeBinaryFromReader(message: Argon2idComputeRequest, reader: jspb.BinaryReader): Argon2idComputeRequest;
}

export namespace Argon2idComputeRequest {
  export type AsObject = {
    password: string;
  };
}

export class Argon2idComputeResponse extends jspb.Message {
  constructor();
  constructor(opt_data?: Argon2idComputeResponse.AsObject);
  getHashed(): string;
  setHashed(value: string): Argon2idComputeResponse;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Argon2idComputeResponse.AsObject;
  static toObject(includeInstance: boolean, msg: Argon2idComputeResponse): Argon2idComputeResponse.AsObject;
  static serializeBinaryToWriter(message: Argon2idComputeResponse, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Argon2idComputeResponse;
  static deserializeBinaryFromReader(message: Argon2idComputeResponse, reader: jspb.BinaryReader): Argon2idComputeResponse;
}

export namespace Argon2idComputeResponse {
  export type AsObject = {
    hashed: string;
  };
}

export class Argon2idVerifyRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: Argon2idVerifyRequest.AsObject);
  getPassword(): string;
  setPassword(value: string): Argon2idVerifyRequest;

  getHashed(): string;
  setHashed(value: string): Argon2idVerifyRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Argon2idVerifyRequest.AsObject;
  static toObject(includeInstance: boolean, msg: Argon2idVerifyRequest): Argon2idVerifyRequest.AsObject;
  static serializeBinaryToWriter(message: Argon2idVerifyRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Argon2idVerifyRequest;
  static deserializeBinaryFromReader(message: Argon2idVerifyRequest, reader: jspb.BinaryReader): Argon2idVerifyRequest;
}

export namespace Argon2idVerifyRequest {
  export type AsObject = {
    password: string;
    hashed: string;
  };
}

