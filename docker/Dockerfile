FROM ros:jazzy-ros-base-noble

# Optional mirror for this layer only. Keep the base image's signed-by configuration.
ARG APT_MIRROR
RUN --mount=type=cache,id=control-noble-debs,target=/var/cache/apt,sharing=locked \
    set -eux; \
    sources=/etc/apt/sources.list.d; \
    if [ -n "$APT_MIRROR" ]; then \
        for file in "$sources"/ubuntu.sources "$sources"/ros2.sources; do \
            cp "$file" "/tmp/$(basename "$file")"; \
            sed -e '/^Types:/s/ deb-src//g' \
                -e "s|http://archive.ubuntu.com/ubuntu|$APT_MIRROR/ubuntu|g" \
                -e "s|http://security.ubuntu.com/ubuntu|$APT_MIRROR/ubuntu|g" \
                -e "s|http://packages.ros.org/ros2/ubuntu|$APT_MIRROR/ros2/ubuntu|g" \
                "/tmp/$(basename "$file")" > "$file"; \
        done; \
    fi; \
    mv /etc/apt/apt.conf.d/docker-clean /tmp/docker-clean; \
    apt-get -o Acquire::Retries=3 -o APT::Update::Error-Mode=any update; \
    DEBIAN_FRONTEND=noninteractive apt-get -o Acquire::Retries=3 install -y --no-install-recommends \
        ros-jazzy-ros-gz ros-jazzy-rviz2 \
        ros-jazzy-ros2-control ros-jazzy-ros2-controllers \
        ros-jazzy-gz-ros2-control ros-jazzy-gz-ros2-control-demos \
        ros-jazzy-xacro ros-jazzy-robot-state-publisher ros-jazzy-joint-state-publisher \
        ros-jazzy-kdl-parser ros-jazzy-urdf ros-jazzy-sensor-msgs \
        build-essential cmake ninja-build gdb libeigen3-dev can-utils \
        python3-numpy python3-scipy python3-matplotlib python3-tk python3-venv python3-serial \
        libgl1-mesa-dri libgl1 libglx-mesa0 libegl1 mesa-utils fonts-dejavu-core; \
    mv /tmp/docker-clean /etc/apt/apt.conf.d/; \
    if [ -n "$APT_MIRROR" ]; then \
        for file in ubuntu.sources ros2.sources; do cat "/tmp/$file" > "$sources/$file"; rm "/tmp/$file"; done; \
    fi; \
    rm -rf /var/lib/apt/lists/*

# Use the distro NumPy/SciPy ABI shared with rclpy and /usr/bin/python3.
RUN python3 -m venv /tmp/control-installer \
    && /tmp/control-installer/bin/pip install --no-cache-dir --only-binary=:all: \
        --no-deps --target=/opt/control-python control==0.10.2 \
    && rm -rf /tmp/control-installer
ENV PYTHONPATH=/opt/control-python \
    COLCON_DEFAULTS_FILE=/etc/control-colcon.yaml
RUN printf '%s\n' 'build:' '  cmake-args:' '    - -DCMAKE_CXX_STANDARD=20' \
        '    - -DCMAKE_CXX_STANDARD_REQUIRED=ON' '    - -DCMAKE_CXX_EXTENSIONS=OFF' \
        > "$COLCON_DEFAULTS_FILE" \
    && echo 'static_assert(__cplusplus >= 202002L);' | g++ -std=c++20 -x c++ -fsyntax-only - \
    && /ros_entrypoint.sh python3 -c 'import rclpy, control, numpy, scipy, matplotlib, serial'
WORKDIR /work
CMD ["bash"]
