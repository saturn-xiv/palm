from google.protobuf import empty_pb2 as _empty_pb2
from google.protobuf.internal import containers as _containers
from google.protobuf.internal import enum_type_wrapper as _enum_type_wrapper
from google.protobuf import descriptor as _descriptor
from google.protobuf import message as _message
from collections.abc import Iterable as _Iterable, Mapping as _Mapping
from typing import ClassVar as _ClassVar, Optional as _Optional, Union as _Union

DESCRIPTOR: _descriptor.FileDescriptor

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

class Oauth2State(_message.Message):
    __slots__ = ("type", "user")
    class Type(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        GOOGLE: _ClassVar[Oauth2State.Type]
        WECHAT: _ClassVar[Oauth2State.Type]
        FACEBOOK: _ClassVar[Oauth2State.Type]
    GOOGLE: Oauth2State.Type
    WECHAT: Oauth2State.Type
    FACEBOOK: Oauth2State.Type
    TYPE_FIELD_NUMBER: _ClassVar[int]
    USER_FIELD_NUMBER: _ClassVar[int]
    type: Oauth2State.Type
    user: str
    def __init__(self, type: _Optional[_Union[Oauth2State.Type, str]] = ..., user: _Optional[str] = ...) -> None: ...

class CreateUserByEmailRequest(_message.Message):
    __slots__ = ("name", "email", "password")
    NAME_FIELD_NUMBER: _ClassVar[int]
    EMAIL_FIELD_NUMBER: _ClassVar[int]
    PASSWORD_FIELD_NUMBER: _ClassVar[int]
    name: str
    email: str
    password: str
    def __init__(self, name: _Optional[str] = ..., email: _Optional[str] = ..., password: _Optional[str] = ...) -> None: ...

class SetPasswordForEmailUserRequest(_message.Message):
    __slots__ = ("email", "password")
    EMAIL_FIELD_NUMBER: _ClassVar[int]
    PASSWORD_FIELD_NUMBER: _ClassVar[int]
    email: str
    password: str
    def __init__(self, email: _Optional[str] = ..., password: _Optional[str] = ...) -> None: ...

class UserIndexResponse(_message.Message):
    __slots__ = ("items", "pagination")
    class Item(_message.Message):
        __slots__ = ("id", "sn", "name", "label", "type")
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
        ID_FIELD_NUMBER: _ClassVar[int]
        SN_FIELD_NUMBER: _ClassVar[int]
        NAME_FIELD_NUMBER: _ClassVar[int]
        LABEL_FIELD_NUMBER: _ClassVar[int]
        TYPE_FIELD_NUMBER: _ClassVar[int]
        id: int
        sn: str
        name: str
        label: str
        type: UserIndexResponse.Item.Type
        def __init__(self, id: _Optional[int] = ..., sn: _Optional[str] = ..., name: _Optional[str] = ..., label: _Optional[str] = ..., type: _Optional[_Union[UserIndexResponse.Item.Type, str]] = ...) -> None: ...
    ITEMS_FIELD_NUMBER: _ClassVar[int]
    PAGINATION_FIELD_NUMBER: _ClassVar[int]
    items: _containers.RepeatedCompositeFieldContainer[UserIndexResponse.Item]
    pagination: Pagination
    def __init__(self, items: _Optional[_Iterable[_Union[UserIndexResponse.Item, _Mapping]]] = ..., pagination: _Optional[_Union[Pagination, _Mapping]] = ...) -> None: ...

class UserToken(_message.Message):
    __slots__ = ()
    class Audience(int, metaclass=_enum_type_wrapper.EnumTypeWrapper):
        __slots__ = ()
        SIGN_IN: _ClassVar[UserToken.Audience]
        HYDRANGEA_JOB: _ClassVar[UserToken.Audience]
    SIGN_IN: UserToken.Audience
    HYDRANGEA_JOB: UserToken.Audience
    class Payload(_message.Message):
        __slots__ = ("type",)
        TYPE_FIELD_NUMBER: _ClassVar[int]
        type: UserIndexResponse.Item.Type
        def __init__(self, type: _Optional[_Union[UserIndexResponse.Item.Type, str]] = ...) -> None: ...
    def __init__(self) -> None: ...
