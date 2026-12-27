# PALM - An open-source online education solution

## Setup

- PostgreSql

  ```sql
  CREATE USER www WITH PASSWORD 'change-me';

  CREATE DATABASE palm_dev WITH OWNER www ENCODING='UTF8';
  ```

- RabbitMq

  ```bash
  sudo rabbitmqctl add_user www "change-me"

  sudo rabbitmqctl add_vhost palm.dev
  sudo rabbitmqctl set_permissions -p palm.dev www ".*" ".*" ".*"
  ```

## Usage

```bash
git clone https://github.com/saturn-xiv/palm.git ~/workspace/palm
cd ~/workspace/palm
git submodule update --init --recursive
pip install cmake==4.4.5
./scripts/build.sh
```

## Learn more

- [ISO 4217 Currency codes](https://www.iso.org/iso-4217-currency-codes.html)
- [Install WSL](https://docs.microsoft.com/en-us/windows/wsl/install)
- [Keep a changelog](https://keepachangelog.com/en/1.0.0/)
- [Semantic Versioning 2.0.0](https://semver.org/)
- [What's New in Globalization and Localization](<https://docs.microsoft.com/en-us/previous-versions/dotnet/netframework-4.0/dd997383(v=vs.100)?redirectedfrom=MSDN>)
- [ISO 4217 CURRENCY CODES](https://www.iso.org/iso-4217-currency-codes.html)
- [BCP 47](https://www.iana.org/assignments/language-subtag-registry/language-subtag-registry)
- [National Address Database (NAD) Disclaimer](https://www.transportation.gov/gis/national-address-database/national-address-database-nad-disclaimer)
- [Web Tools API Portal](https://www.usps.com/business/web-tools-apis/)
- [Reviewing address formats](https://help.shopify.com/en/manual/shipping/shopify-shipping/reviewing-address-formats)
- [handlebars](https://handlebarsjs.com/guide/)
- [Versioning gRPC services](https://docs.microsoft.com/en-us/aspnet/core/grpc/versioning?view=aspnetcore-6.0)
- [Modified Preorder Tree Traversal](https://gist.github.com/tmilos/f2f999b5839e2d42d751)
- [Media Types](https://www.iana.org/assignments/media-types/media-types.xhtml)
- [Protobuf Version Support](https://protobuf.dev/support/version-support/)
- [Amazon Corretto Downloads](https://downloads.corretto.aws/#/overview)
- [OpenSearch: Codec processor combinations](https://docs.opensearch.org/latest/data-prepper/common-use-cases/codec-processor-combinations/)

### UI

- [Google Fonts](https://developers.google.com/fonts/docs/material_icons#setup_method_2_self_hosting)

### Token

- [Sign in with App Passwords](https://support.google.com/accounts/answer/185833?hl=en)
- [Casbin is a powerful and efficient open-source access control library](https://casbin.org/docs/en/overview)
- [The RBAC96 Model](https://profsandhu.com/cs6393_s12/lecture-rbac96.pdf)
- [Password Hashing Competition](https://www.password-hashing.net/)
- [Security DO's and DON'Ts](https://quasar.dev/security/dos-and-donts)
- [Tinkey overview](https://developers.google.com/tink/tinkey-overview)

- [Amazon Web Search crawlers](https://developer.amazon.com/docs/amazonbot/amazonbot.html)

## Issues

```json

```
