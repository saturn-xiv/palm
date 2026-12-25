import * as jspb from 'google-protobuf'

import * as google_protobuf_empty_pb from 'google-protobuf/google/protobuf/empty_pb'; // proto import: "google/protobuf/empty.proto"
import * as google_protobuf_timestamp_pb from 'google-protobuf/google/protobuf/timestamp_pb'; // proto import: "google/protobuf/timestamp.proto"
import * as google_protobuf_duration_pb from 'google-protobuf/google/protobuf/duration_pb'; // proto import: "google/protobuf/duration.proto"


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

export class JobReportRequest extends jspb.Message {
  constructor();
  constructor(opt_data?: JobReportRequest.AsObject);
  getSn(): string;
  setSn(value: string): JobReportRequest;

  getLaunchedAt(): google_protobuf_timestamp_pb.Timestamp | undefined;
  setLaunchedAt(value?: google_protobuf_timestamp_pb.Timestamp): JobReportRequest;
  hasLaunchedAt(): boolean;
  clearLaunchedAt(): JobReportRequest;

  getElapsed(): google_protobuf_duration_pb.Duration | undefined;
  setElapsed(value?: google_protobuf_duration_pb.Duration): JobReportRequest;
  hasElapsed(): boolean;
  clearElapsed(): JobReportRequest;

  getStatusCode(): number;
  setStatusCode(value: number): JobReportRequest;

  getStdout(): string;
  setStdout(value: string): JobReportRequest;

  getStderr(): string;
  setStderr(value: string): JobReportRequest;

  serializeBinary(): Uint8Array;
  toObject(includeInstance?: boolean): JobReportRequest.AsObject;
  static toObject(includeInstance: boolean, msg: JobReportRequest): JobReportRequest.AsObject;
  static serializeBinaryToWriter(message: JobReportRequest, writer: jspb.BinaryWriter): void;
  static deserializeBinary(bytes: Uint8Array): JobReportRequest;
  static deserializeBinaryFromReader(message: JobReportRequest, reader: jspb.BinaryReader): JobReportRequest;
}

export namespace JobReportRequest {
  export type AsObject = {
    sn: string;
    launchedAt?: google_protobuf_timestamp_pb.Timestamp.AsObject;
    elapsed?: google_protobuf_duration_pb.Duration.AsObject;
    statusCode: number;
    stdout: string;
    stderr: string;
  };
}

