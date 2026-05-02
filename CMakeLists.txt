cmake_minimum_required(VERSION 3.10)
project(SpaceShipShooter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找SFML包
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# 添加可执行文件
add_executable(space_shooter 
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Bullet.cpp
    src/Enemy.cpp
    src/EnemyBullet.cpp
    src/PowerUp.cpp
    src/Boss.cpp
    src/LevelConfig.cpp
)

# 链接SFML库
target_link_libraries(space_shooter sfml-graphics sfml-window sfml-system)

# 设置输出目录
set_target_properties(space_shooter PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
