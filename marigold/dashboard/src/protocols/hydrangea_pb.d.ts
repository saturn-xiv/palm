import * as jspb from 'google-protobuf'

import * as google_protobuf_empty_pb from 'google-protobuf/google/protobuf/empty_pb'; // proto import: "google/protobuf/empty.proto"


export class Task extends jspb.Message {
  constructor();
  constructor(opt_data?: Task.AsObject);
  getSn(): string;
  setSn(value: string): Task;

  getName(): string;
  setName(value: string): Task;

  getSummary(): string;
  setSummary(value: string): Task;

  getVersion(): string;
  setVersion(value: string): Task;

  getScript(): string;
  setScript(value: string): Task;

  getArgsList(): Array<string>;
  setArgsList(value: Array<string>): Task;
  clearArgsList(): Task;
  addArgs(value: string, index?: number): Task;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): Task.AsObject;
  static toObject(includeInstance: boolean, msg: Task): Task.AsObject;
  static serializeBinaryToWriter(message: Task, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): Task;
  static deserializeBinaryFromReader(message: Task, reader: jspb.BinaryReader): Task;
}

export namespace Task {
  export type AsObject = {
    sn: string;
    name: string;
    summary: string;
    version: string;
    script: string;
    argsList: Array<string>;
  };
}

export class JobPushRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: JobPushRequest.AsObject);
  getName(): string;
  setName(value: string): JobPushRequest;

  getArgsList(): Array<string>;
  setArgsList(value: Array<string>): JobPushRequest;
  clearArgsList(): JobPushRequest;
  addArgs(value: string, index?: number): JobPushRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JobPushRequest.AsObject;
  static toObject(includeInstance: boolean, msg: JobPushRequest): JobPushRequest.AsObject;
  static serializeBinaryToWriter(message: JobPushRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JobPushRequest;
  static deserializeBinaryFromReader(message: JobPushRequest, reader: jspb.BinaryReader): JobPushRequest;
}

export namespace JobPushRequest {
  export type AsObject = {
    name: string;
    argsList: Array<string>;
  };
}

