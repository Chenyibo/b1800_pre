# Development environment for C project
FROM gcc:11-bullseye

# Install make and other build tools
RUN apt-get update && \
    apt-get install -y make && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /workspace

# Copy project files
COPY . /workspace/

# Default to bash shell for development
CMD ["/bin/bash"]