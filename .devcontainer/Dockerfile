FROM ubuntu:26.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    clang \
    clangd \
    clang-tidy \
    cmake \
    git \
    ninja-build \
    python3 \
    ssh \
    curl \
    ca-certificates \
    nano \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# COPY --from=ghcr.io/astral-sh/uv:latest /uv /uvx /bin/

ENV CC=clang
ENV CXX=clang++

USER ubuntu
