# Shared by the Bash entrypoints in this directory.
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
image=${CONTROL_IMAGE:-control-sim:jazzy-v1.0}
name=${CONTROL_CONTAINER:-control-learning}
