# pixi-ros2-colcon-example

## Prerequisites

1. [Docker](https://docs.docker.com/engine/install/ubuntu/)
1. [pixi](https://pixi.prefix.dev/latest/installation/)
1. [direnv](https://pixi.prefix.dev/latest/integration/third_party/direnv/)
1. Allow [direnv](https://direnv.net/) at workspace root: `direnv allow`
1. Setup the [colcon mixins repository](https://github.com/colcon/colcon-mixin-repository): `pixi run setup-mixins`

## Build

To build locally run:

```console
pixi run build
```

To build the `runtime` docker container, run:

```console
docker buildx bake --file docker/docker-bake.hcl runtime
```

## Run

To run the `my_test_node` ROS2 node, run:

```console
ros2 run my_test_pkg my_test_node
```

To run the `my_test_node` ROS2 node in the docker container, run:

```console
docker run --rm -it pixi-ros2-colon-example/runtime:local
```
