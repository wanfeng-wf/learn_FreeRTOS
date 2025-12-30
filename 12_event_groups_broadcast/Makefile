TARGET_EXEC = event_groups_broadcast
BUILD_DIR = ./build

# --- 编译器工具链 ---
# 本地模拟使用宿主机 gcc，不需要交叉编译前缀
CROSS_COMPILE ?= 
CC = $(CROSS_COMPILE)gcc
# STRIP = $(CROSS_COMPILE)strip # 调试阶段通常不需要 strip

# --- 目录配置 ---
# 源文件目录：包含应用代码和 FreeRTOS 源码
SRC_DIRS := ./App \
            ./FreeRTOS/Source

# 递归查找所有的 .c 文件
SRCS := $(shell find $(SRC_DIRS) -name '*.c')

# 自动查找包含路径 (递归查找所有子目录作为头文件路径)
INC_DIRS := $(shell find $(SRC_DIRS) -type d)

# 转换为编译器参数
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

# --- 编译参数 ---
# -g:  保留调试信息 (GDB调试必须)
# -Wall: 开启警告
# -pthread: FreeRTOS Posix 模拟器核心依赖 (必须)
# -O0: 关闭优化，方便单步调试
CFLAGS = -g -O0 -Wall -pthread $(INC_FLAGS)

# --- 链接参数 ---
# -pthread: 链接线程库
LDFLAGS = -pthread -Wl,--gc-sections

# 模拟器通常只需要标准库
LDLIBS = 

# --- 构建逻辑 (保持原结构) ---
TARGET = $(BUILD_DIR)/$(TARGET_EXEC)
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

all: $(TARGET)

# 链接
$(TARGET): $(OBJS)
	@echo "Linking $@"
	@mkdir -p $(dir $@)
	@$(CC) $(LDFLAGS) -o $@ $(OBJS) $(LDLIBS)
	@echo "Build complete."
	@echo "File size:"
	@du -h $@

# 编译
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<"
	@$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

# --- 辅助命令 ---
# 运行目标
run: $(TARGET)
	@echo "Running $(TARGET)..."
	@./$(TARGET)

clean:
	@echo "Cleaning build directory..."
	@rm -rf $(BUILD_DIR)

.PHONY: all clean run

-include $(DEPS)