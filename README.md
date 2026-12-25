# C-Practices

A collection of C programming practices, utilities, and project templates.

## Project Structure

```
C-Practices/
├── include/          # Header files
│   └── call_llm.h    # URL reachability utilities
├── src/              # Source files
│   ├── main.c        # Main entry point
│   └── call_llm.c    # URL reachability implementation
├── Makefile          # Build configuration
├── LICENSE           # Software license
├── README.md         # This file
└── .gitignore        # Git ignore rules
```

## Features

- **URL Reachability Check**: Verify if a URL is reachable via HTTP
- **libcurl Integration**: Uses libcurl for HTTP requests
- **Timeout Support**: 10-second timeout per request
- **Cross-platform**: Works on any system with libcurl and a C compiler

## Building

```bash
# Clone or download
git clone <repository-url>
cd C-Practices

# Build the project
make

# Clean build artifacts
make clean
```

## Running

```bash
./main
```

Output:
```
C-Practices: URL Reachability Check
===================================
✓ https://www.example.com is reachable.
✓ https://www.github.com is reachable.
✗ https://www.invalid.example is not reachable.
```

## License

See LICENSE for details.