# HYACINTH - gRPC services and workers for chrysanthemum project

## Usage

```bash
# Initial python3 virtual env
$ sudo apt install python3-full python3-dev build-essential libpq-dev libmysql-client-dev
$ python3 -m venv $PWD/tmp/python

# Load virtual env vars
$ source $PWD/tmp/python/bin/activate
$ cd hyacinth/
# Install dependencies for development
> python3 -m pip install -e .
# start rpc server
> python3 -m hyacinth -d -p 11002

# Install for production
> pip install build
> python3 -m build

# Install on server
> pip install dist/hyacinth-0.0.post1.dev55+gbb042346a.d20261220-py3-none-any.whl
> hyacinth -h
```

## Documents

- [Casbin Service](https://casbin.apache.org/docs/service/)
