cmake_minimum_required(VERSION 3.15)
project(project_801)

set(CMAKE_CXX_STANDARD 14)

# مشخص کردن مسیر ماژول‌های CMake
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${PROJECT_SOURCE_DIR}/cmake/modules")

# مشخص کردن مسیر SDL2
set(SDL2_PATH "${PROJECT_SOURCE_DIR}/SDL2")

# پیدا کردن SDL2
find_package(SDL2 REQUIRED)

# اضافه کردن مسیرهای include
include_directories(${SDL2_INCLUDE_DIR})

# مشخص کردن فایل‌های سورس - با مسیر کامل
set(SOURCE_FILES "${PROJECT_SOURCE_DIR}/main.cpp")

# ساخت فایل اجرایی
add_executable(${PROJECT_NAME} ${SOURCE_FILES})

# لینک کردن کتابخانه‌ها
target_link_libraries(${PROJECT_NAME} ${SDL2_LIBRARIES})

# توی ویندوز، باید یه سری کتابخونه دیگه هم لینک بشن
if (WIN32)
    target_link_libraries(${PROJECT_NAME}
            -lmingw32
            -lSDL2main
            -lSDL2
            -lm
            -ldinput8
            -ldxguid
            -ldxerr8
            -luser32
            -lgdi32
            -lwinmm
            -limm32
            -lole32
            -loleaut32
            -lshell32
            -lversion
            -luuid)
endif()