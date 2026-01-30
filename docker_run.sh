#!/bin/bash

echo "========================================"
echo "   五子棋 - Docker 启动"
echo "========================================"
echo

cd "$(dirname "$0")"

OS="$(uname -s)"

# 检查 Docker
if ! command -v docker &> /dev/null; then
    echo "[ERROR] Docker 未安装"
    echo "请先安装 Docker: https://www.docker.com/get-started"
    exit 1
fi

# 根据系统配置 X11
case "$OS" in
    Darwin)
        echo "[INFO] 检测到 macOS"
        
        # 检查 XQuartz
        if ! command -v xquartz &> /dev/null && [ ! -d "/Applications/Utilities/XQuartz.app" ]; then
            echo "[WARN] XQuartz 未安装，正在安装..."
            brew install --cask xquartz
            echo "[INFO] XQuartz 已安装，请重启电脑后再运行此脚本"
            exit 0
        fi
        
        # 启动 XQuartz
        open -a XQuartz
        sleep 2
        
        # 允许本地连接
        xhost +localhost 2>/dev/null || true
        
        # 设置 DISPLAY
        export DISPLAY=host.docker.internal:0
        ;;
        
    Linux)
        echo "[INFO] 检测到 Linux"
        
        # 允许本地 Docker 连接 X11
        xhost +local:docker 2>/dev/null || true
        
        # 使用本地 DISPLAY
        export DISPLAY=${DISPLAY:-:0}
        ;;
        
    *)
        echo "[ERROR] 不支持的操作系统: $OS"
        echo "Windows 用户请使用 build_and_run.bat"
        exit 1
        ;;
esac

echo "[INFO] DISPLAY=$DISPLAY"
echo

# 构建并运行
echo "[INFO] 构建 Docker 镜像..."
docker-compose build

if [ $? -ne 0 ]; then
    echo "[ERROR] Docker 构建失败"
    exit 1
fi

echo
echo "[INFO] 启动游戏..."
docker-compose up

echo
echo "[INFO] 游戏已退出"
