#!/bin/bash
NAMESPACE="${1:-codebase_b1800_app}"
docker build -t "$NAMESPACE" .