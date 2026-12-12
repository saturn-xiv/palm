# CHRYSANTHEMUM

## Testing

### gRPC

- Start server

```bash
cmake --build ../build/x86_64
../build/x86_64/chrysanthemum/chrysanthemum -d rpc -p 8080
```

- Running client

```bash
grpcurl -d '{}' -plaintext 127.0.0.1:8080 palm.portal.v1.Site/heartbeat
```
