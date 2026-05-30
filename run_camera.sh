#!/bin/bash
set -e

cd "$(dirname "$0")"

# Disable AT-SPI bridge warning in minimal desktop/container environments.
NO_AT_BRIDGE=1 ./camera
