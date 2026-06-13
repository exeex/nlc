FROM mcr.microsoft.com/devcontainers/cpp:2-debian13

ARG REINSTALL_CMAKE_VERSION_FROM_SOURCE="none"

# Optionally install the cmake for vcpkg
COPY .devcontainer/reinstall-cmake.sh /tmp/
COPY scripts/install_qemu_rv64.sh /tmp/

RUN if [ "${REINSTALL_CMAKE_VERSION_FROM_SOURCE}" != "none" ]; then \
        chmod +x /tmp/reinstall-cmake.sh && /tmp/reinstall-cmake.sh ${REINSTALL_CMAKE_VERSION_FROM_SOURCE}; \
    fi \
    && rm -f /tmp/reinstall-cmake.sh

RUN chmod +x /tmp/install_qemu_rv64.sh \
    && DEBIAN_FRONTEND=noninteractive /tmp/install_qemu_rv64.sh \
    && DEBIAN_FRONTEND=noninteractive apt-get install -y flex bison bc libssl-dev python-is-python3 \
    && rm -f /tmp/install_qemu_rv64.sh \
    && rm -rf /var/lib/apt/lists/*


# [Optional] Uncomment this section to install additional vcpkg ports.
# RUN su vscode -c "${VCPKG_ROOT}/vcpkg install <your-port-name-here>"

# [Optional] Uncomment this section to install additional packages.
# RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
#     && apt-get -y install --no-install-recommends <your-package-list-here>
