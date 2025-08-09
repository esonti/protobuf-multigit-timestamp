# Proto Development Guide

This service owns its API definitions in the `proto/` directory. Follow this guide for developing and publishing proto changes.

## Development Workflow

### 1. Local Development
```bash
# Make changes to proto files in proto/timestamp/v1/
vim proto/timestamp/v1/timestamp.proto

# Validate changes locally
buf lint
buf breaking --against '.git#branch=main'

# Generate code for testing
buf generate

# Test your service implementation
./build.sh && ./build/timestamp_server
```

### 2. Publishing to Central Registry

When your API changes are ready for consumption by other services:

#### Automatic Publishing (Recommended)
1. Create a PR with your proto changes
2. After review and approval, merge to `main` branch  
3. CI/CD will automatically:
   - Validate proto files
   - Check for breaking changes
   - Publish to central registry via PR
   - Archive versioned APIs

#### Manual Publishing
```bash
# Navigate to central registry
cd ../protobuf-multigit-central-registry

# Publish your protos
./scripts/publish.sh \
  -s timestamp \
  -r ../protobuf-multigit-timestamp \
  -p proto \
  -v v1.20250808.abc123

# Commit and push changes
git add .
git commit -m "Publish timestamp service v1.20250808.abc123"
git push
```

### 3. Version Management

- **Development**: Make changes in your `proto/` directory
- **Staging**: Test with local code generation  
- **Publishing**: Automated CI/CD or manual publish script
- **Consumption**: Other services consume from central registry

## Breaking Changes

- Always run `buf breaking` before publishing
- Breaking changes require version bumps and coordination
- Consider backwards compatibility patterns:
  - Optional fields for additions
  - Deprecated fields for removals
  - New service methods instead of modifying existing ones

## Best Practices

1. **Semantic Versioning**: Use meaningful version numbers
2. **Documentation**: Update proto comments for API changes
3. **Testing**: Validate generated code compiles and works
4. **Communication**: Coordinate breaking changes with consumers
