# syntax=docker/dockerfile:1
ARG GCC_VERSION=15.2.0

# ---- yuki-tool をソースからビルド (x86-64 / ARM64 共通) ----
FROM gcc:${GCC_VERSION} AS yuki
ARG YUKI_TOOL_VERSION=v0.5.0
ENV RUSTUP_HOME=/opt/rustup CARGO_HOME=/opt/cargo PATH=/opt/cargo/bin:$PATH
RUN curl -fsSL https://sh.rustup.rs | sh -s -- -y --profile minimal \
  && cargo install --git https://github.com/yuki2006/yukicoder_tools \
  --tag ${YUKI_TOOL_VERSION} --root /out

# ---- 本体 ----
FROM gcc:${GCC_VERSION}
# python3-optuna: cpe ahc tune (パラメータ調整)。Debian の Python は pip で直接入れられない (externally-managed) ので apt で入れる
# cpe ahc prof (プロファイル) は gprof (binutils に入っている) を使う。perf は CAP_PERFMON が無いと記録できないので入れていない
RUN apt-get update && apt-get install -y --no-install-recommends \
  python3 git gdb less clang-format python3-optuna \
  && rm -rf /var/lib/apt/lists/*

# AtCoder Library
ARG ACL_VERSION=v1.6
RUN git clone --depth 1 --branch ${ACL_VERSION} \
  https://github.com/atcoder/ac-library /opt/ac-library

# testlib (0.9.45)。タグは 0.9.41 で止まっているので、コミットで固定する
ARG TESTLIB_COMMIT=1e4e8a24c79c6bad3becbdb5a332ffc352b7d5dd
RUN git init -q /opt/testlib \
  && git -C /opt/testlib fetch -q --depth 1 https://github.com/MikeMirzayanov/testlib ${TESTLIB_COMMIT} \
  && git -C /opt/testlib -c advice.detachedHead=false checkout -q FETCH_HEAD \
  && cp /opt/testlib/testlib.h /usr/local/include/

# yuki-tool
COPY --from=yuki /out/bin/yuki-tool /usr/local/bin/yuki-tool

# Rust (AHC の公式ツール = 入力生成・ローカルテスタ・ビジュアライザ のビルド用)。
# yuki-tool のビルドに使ったものを持ってくる。ダウンロードしたクレートは、キャッシュ用のボリュームに置く
COPY --from=yuki /opt/rustup /opt/rustup
COPY --from=yuki /opt/cargo/bin /opt/cargo/bin
ENV RUSTUP_HOME=/opt/rustup CARGO_HOME=/root/.cache/cargo PATH=/opt/cargo/bin:$PATH

ENV CPLUS_INCLUDE_PATH=/opt/ac-library LANG=C.UTF-8

RUN printf '#!/bin/sh\nexec python3 /workspaces/cp-env/tools/cpe "$@"\n' > /usr/local/bin/cpe \
 && chmod +x /usr/local/bin/cpe
