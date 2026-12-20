import datetime

from google.protobuf import empty_pb2 as _empty_pb2
from google.protobuf import timestamp_pb2 as _timestamp_pb2
from google.protobuf.internal import containers as _containers
from google.protobuf.internal import enum_type_wrapper as _enum_type_wrapper
from google.protobuf import descriptor as _descriptor
from google.protobuf import message as _message
from collections.abc import Iterable as _Iterable, Mapping as _Mapping
from typing import ClassVar as _ClassVar, Optional as _Optional, Union as _Union

DESCRIPTOR: _descriptor.FileDescriptor

class Author(_message.Message):
    __slots__ = ("sn", "name")
    SN_FIELD_NUMBER: _ClassVar[int]
    NAME_FIELD_NUMBER: _ClassVar[int]
    sn: str
    name: str
    def __init__(self, sn: _Optional[str] = ..., name: _Optional[str] = ...) -> None: ...

class Content(_message.Message):
    __slots__ = ("editor", "body")
    class Editor(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        TEXTAREA: _ClassVar[Content.Editor]
    TEXTAREA: Content.Editor
    EDITOR_FIELD_NUMBER: _ClassVar[int]
    BODY_FIELD_NUMBER: _ClassVar[int]
    editor: Content.Editor
    body: str
    def __init__(self, editor: _Optional[_Union[Content.Editor, str]] = ..., body: _Optional[str] = ...) -> None: ...

class PasswordBox(_message.Message):
    __slots__ = ("payload", "salt")
    PAYLOAD_FIELD_NUMBER: _ClassVar[int]
    SALT_FIELD_NUMBER: _ClassVar[int]
    payload: str
    salt: float
    def __init__(self, payload: _Optional[str] = ..., salt: _Optional[float] = ...) -> None: ...

class Page(_message.Message):
    __slots__ = ("index", "size")
    INDEX_FIELD_NUMBER: _ClassVar[int]
    SIZE_FIELD_NUMBER: _ClassVar[int]
    index: int
    size: int
    def __init__(self, index: _Optional[int] = ..., size: _Optional[int] = ...) -> None: ...

class Pagination(_message.Message):
    __slots__ = ("total", "index", "size", "pages", "next", "previous")
    TOTAL_FIELD_NUMBER: _ClassVar[int]
    INDEX_FIELD_NUMBER: _ClassVar[int]
    SIZE_FIELD_NUMBER: _ClassVar[int]
    PAGES_FIELD_NUMBER: _ClassVar[int]
    NEXT_FIELD_NUMBER: _ClassVar[int]
    PREVIOUS_FIELD_NUMBER: _ClassVar[int]
    total: int
    index: int
    size: int
    pages: int
    next: bool
    previous: bool
    def __init__(self, total: _Optional[int] = ..., index: _Optional[int] = ..., size: _Optional[int] = ..., pages: _Optional[int] = ..., next: _Optional[bool] = ..., previous: _Optional[bool] = ...) -> None: ...

class IdRequest(_message.Message):
    __slots__ = ("id",)
    ID_FIELD_NUMBER: _ClassVar[int]
    id: int
    def __init__(self, id: _Optional[int] = ...) -> None: ...

class UserLogsResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id", "plugin", "ip", "message", "created_at")
        class Level(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
            __slots__ = ()
            DEBUG: _ClassVar[UserLogsResponse.Item.Level]
            INFO: _ClassVar[UserLogsResponse.Item.Level]
            WARN: _ClassVar[UserLogsResponse.Item.Level]
            ERROR: _ClassVar[UserLogsResponse.Item.Level]
            FAIL: _ClassVar[UserLogsResponse.Item.Level]
        DEBUG: UserLogsResponse.Item.Level
        INFO: UserLogsResponse.Item.Level
        WARN: UserLogsResponse.Item.Level
        ERROR: UserLogsResponse.Item.Level
        FAIL: UserLogsResponse.Item.Level
        ID_FIELD_NUMBER: _ClassVar[int]
        PLUGIN_FIELD_NUMBER: _ClassVar[int]
        IP_FIELD_NUMBER: _ClassVar[int]
        MESSAGE_FIELD_NUMBER: _ClassVar[int]
        CREATED_AT_FIELD_NUMBER: _ClassVar[int]
        id: int
        plugin: str
        ip: str
        message: str
        created_at: _timestamp_pb2.Timestamp
        def __init__(self, id: _Optional[int] = ..., plugin: _Optional[str] = ..., ip: _Optional[str] = ..., message: _Optional[str] = ..., created_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[UserLogsResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[UserLogsResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class UserIndexResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id", "sn", "name", "avatar", "lang", "timezone", "sign_in_count", "current_sign_in_ip", "current_sign_in_at", "last_sign_in_ip", "last_sign_in_at", "locked_at", "deleted_at", "updated_at")
        class Type(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
            __slots__ = ()
            EMAIL: _ClassVar[UserIndexResponse.Item.Type]
            SMS: _ClassVar[UserIndexResponse.Item.Type]
            GOOGLE_OAUTH2: _ClassVar[UserIndexResponse.Item.Type]
            WECHAT_OAUTH2: _ClassVar[UserIndexResponse.Item.Type]
            WECHAT_MINI_PROGRAM: _ClassVar[UserIndexResponse.Item.Type]
            FACEBOOK_OAUTH2: _ClassVar[UserIndexResponse.Item.Type]
        EMAIL: UserIndexResponse.Item.Type
        SMS: UserIndexResponse.Item.Type
        GOOGLE_OAUTH2: UserIndexResponse.Item.Type
        WECHAT_OAUTH2: UserIndexResponse.Item.Type
        WECHAT_MINI_PROGRAM: UserIndexResponse.Item.Type
        FACEBOOK_OAUTH2: UserIndexResponse.Item.Type
        class TokenPayload(_message.Message):
            __slots__ = ("type",)
            TYPE_FIELD_NUMBER: _ClassVar[int]
            type: UserIndexResponse.Item.Type
            def __init__(self, type: _Optional[_Union[UserIndexResponse.Item.Type, str]] = ...) -> None: ...
        class Oauth2State(_message.Message):
            __slots__ = ("type", "sn")
            class Type(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
                __slots__ = ()
                GOOGLE: _ClassVar[UserIndexResponse.Item.Oauth2State.Type]
                WECHAT: _ClassVar[UserIndexResponse.Item.Oauth2State.Type]
                FACEBOOK: _ClassVar[UserIndexResponse.Item.Oauth2State.Type]
            GOOGLE: UserIndexResponse.Item.Oauth2State.Type
            WECHAT: UserIndexResponse.Item.Oauth2State.Type
            FACEBOOK: UserIndexResponse.Item.Oauth2State.Type
            TYPE_FIELD_NUMBER: _ClassVar[int]
            SN_FIELD_NUMBER: _ClassVar[int]
            type: UserIndexResponse.Item.Oauth2State.Type
            sn: str
            def __init__(self, type: _Optional[_Union[UserIndexResponse.Item.Oauth2State.Type, str]] = ..., sn: _Optional[str] = ...) -> None: ...
        ID_FIELD_NUMBER: _ClassVar[int]
        SN_FIELD_NUMBER: _ClassVar[int]
        NAME_FIELD_NUMBER: _ClassVar[int]
        AVATAR_FIELD_NUMBER: _ClassVar[int]
        LANG_FIELD_NUMBER: _ClassVar[int]
        TIMEZONE_FIELD_NUMBER: _ClassVar[int]
        SIGN_IN_COUNT_FIELD_NUMBER: _ClassVar[int]
        CURRENT_SIGN_IN_IP_FIELD_NUMBER: _ClassVar[int]
        CURRENT_SIGN_IN_AT_FIELD_NUMBER: _ClassVar[int]
        LAST_SIGN_IN_IP_FIELD_NUMBER: _ClassVar[int]
        LAST_SIGN_IN_AT_FIELD_NUMBER: _ClassVar[int]
        LOCKED_AT_FIELD_NUMBER: _ClassVar[int]
        DELETED_AT_FIELD_NUMBER: _ClassVar[int]
        UPDATED_AT_FIELD_NUMBER: _ClassVar[int]
        id: int
        sn: str
        name: str
        avatar: str
        lang: str
        timezone: str
        sign_in_count: int
        current_sign_in_ip: str
        current_sign_in_at: _timestamp_pb2.Timestamp
        last_sign_in_ip: str
        last_sign_in_at: _timestamp_pb2.Timestamp
        locked_at: _timestamp_pb2.Timestamp
        deleted_at: _timestamp_pb2.Timestamp
        updated_at: _timestamp_pb2.Timestamp
        def __init__(self, id: _Optional[int] = ..., sn: _Optional[str] = ..., name: _Optional[str] = ..., avatar: _Optional[str] = ..., lang: _Optional[str] = ..., timezone: _Optional[str] = ..., sign_in_count: _Optional[int] = ..., current_sign_in_ip: _Optional[str] = ..., current_sign_in_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., last_sign_in_ip: _Optional[str] = ..., last_sign_in_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., locked_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., deleted_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., updated_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[UserIndexResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[UserIndexResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class UserSetProfileRequest(_message.Message):
    __slots__ = ("id", "name", "avatar", "lang", "timezone")
    ID_FIELD_NUMBER: _ClassVar[int]
    NAME_FIELD_NUMBER: _ClassVar[int]
    AVATAR_FIELD_NUMBER: _ClassVar[int]
    LANG_FIELD_NUMBER: _ClassVar[int]
    TIMEZONE_FIELD_NUMBER: _ClassVar[int]
    id: int
    name: str
    avatar: str
    lang: str
    timezone: str
    def __init__(self, id: _Optional[int] = ..., name: _Optional[str] = ..., avatar: _Optional[str] = ..., lang: _Optional[str] = ..., timezone: _Optional[str] = ...) -> None: ...

class UserByEmailSetPasswordRequest(_message.Message):
    __slots__ = ("id", "password")
    ID_FIELD_NUMBER: _ClassVar[int]
    PASSWORD_FIELD_NUMBER: _ClassVar[int]
    id: int
    password: str
    def __init__(self, id: _Optional[int] = ..., password: _Optional[str] = ...) -> None: ...

class UserByEmailIndexResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id", "sn", "email", "name", "avatar", "item", "confirmed_at", "locked_at", "deleted_at", "updated_at")
        ID_FIELD_NUMBER: _ClassVar[int]
        SN_FIELD_NUMBER: _ClassVar[int]
        EMAIL_FIELD_NUMBER: _ClassVar[int]
        NAME_FIELD_NUMBER: _ClassVar[int]
        AVATAR_FIELD_NUMBER: _ClassVar[int]
        ITEM_FIELD_NUMBER: _ClassVar[int]
        CONFIRMED_AT_FIELD_NUMBER: _ClassVar[int]
        LOCKED_AT_FIELD_NUMBER: _ClassVar[int]
        DELETED_AT_FIELD_NUMBER: _ClassVar[int]
        UPDATED_AT_FIELD_NUMBER: _ClassVar[int]
        id: int
        sn: str
        email: str
        name: str
        avatar: str
        item: UserIndexResponse.Item
        confirmed_at: _timestamp_pb2.Timestamp
        locked_at: _timestamp_pb2.Timestamp
        deleted_at: _timestamp_pb2.Timestamp
        updated_at: _timestamp_pb2.Timestamp
        def __init__(self, id: _Optional[int] = ..., sn: _Optional[str] = ..., email: _Optional[str] = ..., name: _Optional[str] = ..., avatar: _Optional[str] = ..., item: _Optional[_Union[UserIndexResponse.Item, _Mapping]] = ..., confirmed_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., locked_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., deleted_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ..., updated_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[UserByEmailIndexResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[UserByEmailIndexResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class UserByEmailSignUpRequest(_message.Message):
    __slots__ = ("email", "name", "password", "lang", "timezone", "home")
    EMAIL_FIELD_NUMBER: _ClassVar[int]
    NAME_FIELD_NUMBER: _ClassVar[int]
    PASSWORD_FIELD_NUMBER: _ClassVar[int]
    LANG_FIELD_NUMBER: _ClassVar[int]
    TIMEZONE_FIELD_NUMBER: _ClassVar[int]
    HOME_FIELD_NUMBER: _ClassVar[int]
    email: str
    name: str
    password: str
    lang: str
    timezone: str
    home: str
    def __init__(self, email: _Optional[str] = ..., name: _Optional[str] = ..., password: _Optional[str] = ..., lang: _Optional[str] = ..., timezone: _Optional[str] = ..., home: _Optional[str] = ...) -> None: ...

class UserByEmailChangePasswordRequest(_message.Message):
    __slots__ = ("currentPassword", "newPassword")
    CURRENTPASSWORD_FIELD_NUMBER: _ClassVar[int]
    NEWPASSWORD_FIELD_NUMBER: _ClassVar[int]
    currentPassword: str
    newPassword: str
    def __init__(self, currentPassword: _Optional[str] = ..., newPassword: _Optional[str] = ...) -> None: ...

class UserByEmailSignInRequest(_message.Message):
    __slots__ = ("email", "password")
    EMAIL_FIELD_NUMBER: _ClassVar[int]
    PASSWORD_FIELD_NUMBER: _ClassVar[int]
    email: str
    password: str
    def __init__(self, email: _Optional[str] = ..., password: _Optional[str] = ...) -> None: ...

class UserSignInResponse(_message.Message):
    __slots__ = ("token", "sn")
    TOKEN_FIELD_NUMBER: _ClassVar[int]
    SN_FIELD_NUMBER: _ClassVar[int]
    token: str
    sn: str
    def __init__(self, token: _Optional[str] = ..., sn: _Optional[str] = ...) -> None: ...

class UserByEmailRequest(_message.Message):
    __slots__ = ("email", "home")
    EMAIL_FIELD_NUMBER: _ClassVar[int]
    HOME_FIELD_NUMBER: _ClassVar[int]
    email: str
    home: str
    def __init__(self, email: _Optional[str] = ..., home: _Optional[str] = ...) -> None: ...

class UserByEmailTokenRequest(_message.Message):
    __slots__ = ("token", "home")
    TOKEN_FIELD_NUMBER: _ClassVar[int]
    HOME_FIELD_NUMBER: _ClassVar[int]
    token: str
    home: str
    def __init__(self, token: _Optional[str] = ..., home: _Optional[str] = ...) -> None: ...

class UserByEmailResetPasswordRequest(_message.Message):
    __slots__ = ("token", "home")
    TOKEN_FIELD_NUMBER: _ClassVar[int]
    HOME_FIELD_NUMBER: _ClassVar[int]
    token: str
    home: str
    def __init__(self, token: _Optional[str] = ..., home: _Optional[str] = ...) -> None: ...

class CommentIndexResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id", "author", "content", "updated_at")
        ID_FIELD_NUMBER: _ClassVar[int]
        AUTHOR_FIELD_NUMBER: _ClassVar[int]
        CONTENT_FIELD_NUMBER: _ClassVar[int]
        UPDATED_AT_FIELD_NUMBER: _ClassVar[int]
        id: int
        author: Author
        content: Content
        updated_at: _timestamp_pb2.Timestamp
        def __init__(self, id: _Optional[int] = ..., author: _Optional[_Union[Author, _Mapping]] = ..., content: _Optional[_Union[Content, _Mapping]] = ..., updated_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[CommentIndexResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[CommentIndexResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class LocaleSetRequest(_message.Message):
    __slots__ = ("lang", "code", "message")
    LANG_FIELD_NUMBER: _ClassVar[int]
    CODE_FIELD_NUMBER: _ClassVar[int]
    MESSAGE_FIELD_NUMBER: _ClassVar[int]
    lang: str
    code: str
    message: str
    def __init__(self, lang: _Optional[str] = ..., code: _Optional[str] = ..., message: _Optional[str] = ...) -> None: ...

class LocaleIndexResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id",)
        ID_FIELD_NUMBER: _ClassVar[int]
        id: int
        def __init__(self, id: _Optional[int] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[LocaleIndexResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[LocaleIndexResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class LocaleByLangRequest(_message.Message):
    __slots__ = ("lang",)
    LANG_FIELD_NUMBER: _ClassVar[int]
    lang: str
    def __init__(self, lang: _Optional[str] = ...) -> None: ...

class LocaleByLangResponse(_message.Message):
    __slots__ = ("items",)
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[LocaleIndexResponse.Item]
    def __init__(self, items: _Optional[_Iterable[_Union[LocaleIndexResponse.Item, _Mapping]]] = ...) -> None: ...

class SiteHeartbeatResponse(_message.Message):
    __slots__ = ("version", "build_time", "created_at")
    VERSION_FIELD_NUMBER: _ClassVar[int]
    BUILD_TIME_FIELD_NUMBER: _ClassVar[int]
    CREATED_AT_FIELD_NUMBER: _ClassVar[int]
    version: str
    build_time: str
    created_at: _timestamp_pb2.Timestamp
    def __init__(self, version: _Optional[str] = ..., build_time: _Optional[str] = ..., created_at: _Optional[_Union[datetime.datetime, _timestamp_pb2.Timestamp, _Mapping]] = ...) -> None: ...

class TexLiveTask(_message.Message):
    __slots__ = ("entry", "files", "output")
    class Class(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        ARTICLE: _ClassVar[TexLiveTask.Class]
        REPORT: _ClassVar[TexLiveTask.Class]
        BOOK: _ClassVar[TexLiveTask.Class]
        LETTER: _ClassVar[TexLiveTask.Class]
        BEAMER: _ClassVar[TexLiveTask.Class]
    ARTICLE: TexLiveTask.Class
    REPORT: TexLiveTask.Class
    BOOK: TexLiveTask.Class
    LETTER: TexLiveTask.Class
    BEAMER: TexLiveTask.Class
    class FilesEntry(_message.Message):
        __slots__ = ("key", "value")
        KEY_FIELD_NUMBER: _ClassVar[int]
        VALUE_FIELD_NUMBER: _ClassVar[int]
        key: str
        value: bytes
        def __init__(self, key: _Optional[str] = ..., value: _Optional[bytes] = ...) -> None: ...
    ENTRY_FIELD_NUMBER: _ClassVar[int]
    CLASS_FIELD_NUMBER: _ClassVar[int]
    FILES_FIELD_NUMBER: _ClassVar[int]
    OUTPUT_FIELD_NUMBER: _ClassVar[int]
    entry: str
    files: _containers.ScalarMap[str, bytes]
    output: str
    def __init__(self, entry: _Optional[str] = ..., files: _Optional[_Mapping[str, bytes]] = ..., output: _Optional[str] = ..., **kwargs) -> None: ...

class SmsTask(_message.Message):
    __slots__ = ("to", "body", "status_callback")
    FROM_FIELD_NUMBER: _ClassVar[int]
    TO_FIELD_NUMBER: _ClassVar[int]
    BODY_FIELD_NUMBER: _ClassVar[int]
    STATUS_CALLBACK_FIELD_NUMBER: _ClassVar[int]
    to: _containers.RepeatedScalarFieldContainer[str]
    body: str
    status_callback: str
    def __init__(self, to: _Optional[_Iterable[str]] = ..., body: _Optional[str] = ..., status_callback: _Optional[str] = ..., **kwargs) -> None: ...

class EmailTask(_message.Message):
    __slots__ = ("to", "reply_to", "cc", "bcc", "subject", "body", "attachments")
    class Html(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        NONE: _ClassVar[EmailTask.Html]
        FOUNDATION: _ClassVar[EmailTask.Html]
    NONE: EmailTask.Html
    FOUNDATION: EmailTask.Html
    class Address(_message.Message):
        __slots__ = ("name", "email")
        NAME_FIELD_NUMBER: _ClassVar[int]
        EMAIL_FIELD_NUMBER: _ClassVar[int]
        name: str
        email: str
        def __init__(self, name: _Optional[str] = ..., email: _Optional[str] = ...) -> None: ...
    class Body(_message.Message):
        __slots__ = ("html", "content")
        HTML_FIELD_NUMBER: _ClassVar[int]
        CONTENT_FIELD_NUMBER: _ClassVar[int]
        html: EmailTask.Html
        content: str
        def __init__(self, html: _Optional[_Union[EmailTask.Html, str]] = ..., content: _Optional[str] = ...) -> None: ...
    class Attachment(_message.Message):
        __slots__ = ("inline_id", "name", "content_type", "content")
        INLINE_ID_FIELD_NUMBER: _ClassVar[int]
        NAME_FIELD_NUMBER: _ClassVar[int]
        CONTENT_TYPE_FIELD_NUMBER: _ClassVar[int]
        CONTENT_FIELD_NUMBER: _ClassVar[int]
        inline_id: str
        name: str
        content_type: str
        content: bytes
        def __init__(self, inline_id: _Optional[str] = ..., name: _Optional[str] = ..., content_type: _Optional[str] = ..., content: _Optional[bytes] = ...) -> None: ...
    TO_FIELD_NUMBER: _ClassVar[int]
    REPLY_TO_FIELD_NUMBER: _ClassVar[int]
    CC_FIELD_NUMBER: _ClassVar[int]
    BCC_FIELD_NUMBER: _ClassVar[int]
    SUBJECT_FIELD_NUMBER: _ClassVar[int]
    BODY_FIELD_NUMBER: _ClassVar[int]
    ATTACHMENTS_FIELD_NUMBER: _ClassVar[int]
    to: _containers.RepeatedCompositeFieldContainer[EmailTask.Address]
    reply_to: EmailTask.Address
    cc: _containers.RepeatedCompositeFieldContainer[EmailTask.Address]
    bcc: _containers.RepeatedCompositeFieldContainer[EmailTask.Address]
    subject: str
    body: EmailTask.Body
    attachments: _containers.RepeatedCompositeFieldContainer[EmailTask.Attachment]
    def __init__(self, to: _Optional[_Iterable[_Union[EmailTask.Address, _Mapping]]] = ..., reply_to: _Optional[_Union[EmailTask.Address, _Mapping]] = ..., cc: _Optional[_Iterable[_Union[EmailTask.Address, _Mapping]]] = ..., bcc: _Optional[_Iterable[_Union[EmailTask.Address, _Mapping]]] = ..., subject: _Optional[str] = ..., body: _Optional[_Union[EmailTask.Body, _Mapping]] = ..., attachments: _Optional[_Iterable[_Union[EmailTask.Attachment, _Mapping]]] = ...) -> None: ...

class CupsTask(_message.Message):
    __slots__ = ("name", "document", "number_up", "copies", "job_sheet", "media", "orientation", "quality", "sides")
    class JobSheet(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        STANDARD: _ClassVar[CupsTask.JobSheet]
        UNCLASSIFIED: _ClassVar[CupsTask.JobSheet]
        CLASSIFIED: _ClassVar[CupsTask.JobSheet]
        CONFIDENTIAL: _ClassVar[CupsTask.JobSheet]
        SECRET: _ClassVar[CupsTask.JobSheet]
        TOP_SECRET: _ClassVar[CupsTask.JobSheet]
    STANDARD: CupsTask.JobSheet
    UNCLASSIFIED: CupsTask.JobSheet
    CLASSIFIED: CupsTask.JobSheet
    CONFIDENTIAL: CupsTask.JobSheet
    SECRET: CupsTask.JobSheet
    TOP_SECRET: CupsTask.JobSheet
    class Media(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        A4: _ClassVar[CupsTask.Media]
        A3: _ClassVar[CupsTask.Media]
        LETTER: _ClassVar[CupsTask.Media]
    A4: CupsTask.Media
    A3: CupsTask.Media
    LETTER: CupsTask.Media
    class Orientation(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        LABDSCAPE_COUNTER_CLOCKWISE90: _ClassVar[CupsTask.Orientation]
        LABDSCAPE_CLOCKWISE90: _ClassVar[CupsTask.Orientation]
        REVERSE_PORTRAIT: _ClassVar[CupsTask.Orientation]
    LABDSCAPE_COUNTER_CLOCKWISE90: CupsTask.Orientation
    LABDSCAPE_CLOCKWISE90: CupsTask.Orientation
    REVERSE_PORTRAIT: CupsTask.Orientation
    class Quality(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        DRAFT: _ClassVar[CupsTask.Quality]
        NORMAL: _ClassVar[CupsTask.Quality]
        BEST: _ClassVar[CupsTask.Quality]
    DRAFT: CupsTask.Quality
    NORMAL: CupsTask.Quality
    BEST: CupsTask.Quality
    class Sides(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        ONE: _ClassVar[CupsTask.Sides]
        TWO_LONG: _ClassVar[CupsTask.Sides]
        TWO_SHORT: _ClassVar[CupsTask.Sides]
    ONE: CupsTask.Sides
    TWO_LONG: CupsTask.Sides
    TWO_SHORT: CupsTask.Sides
    NAME_FIELD_NUMBER: _ClassVar[int]
    DOCUMENT_FIELD_NUMBER: _ClassVar[int]
    NUMBER_UP_FIELD_NUMBER: _ClassVar[int]
    COPIES_FIELD_NUMBER: _ClassVar[int]
    JOB_SHEET_FIELD_NUMBER: _ClassVar[int]
    MEDIA_FIELD_NUMBER: _ClassVar[int]
    ORIENTATION_FIELD_NUMBER: _ClassVar[int]
    QUALITY_FIELD_NUMBER: _ClassVar[int]
    SIDES_FIELD_NUMBER: _ClassVar[int]
    name: str
    document: bytes
    number_up: int
    copies: int
    job_sheet: CupsTask.JobSheet
    media: CupsTask.Media
    orientation: CupsTask.Orientation
    quality: CupsTask.Quality
    sides: CupsTask.Sides
    def __init__(self, name: _Optional[str] = ..., document: _Optional[bytes] = ..., number_up: _Optional[int] = ..., copies: _Optional[int] = ..., job_sheet: _Optional[_Union[CupsTask.JobSheet, str]] = ..., media: _Optional[_Union[CupsTask.Media, str]] = ..., orientation: _Optional[_Union[CupsTask.Orientation, str]] = ..., quality: _Optional[_Union[CupsTask.Quality, str]] = ..., sides: _Optional[_Union[CupsTask.Sides, str]] = ...) -> None: ...
