group "default" {
  targets = [
    "runtime"
  ]
}

target "runtime" {
  dockerfile = "docker/Dockerfile"
  context = "./"
  platforms = ["linux/amd64"]
  target = "runtime"
  args = { }
  output = ["type=docker,name=pixi-ros2-colon-example/runtime:local"]
}
