#!/bin/bash

# 设置颜色
GREEN='\033[0;32m'
BLUE='\033[0;34m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}=== 校园 AI 助手一键分享启动脚本 ===${NC}"

# 1. 检查并安装 cloudflared
if ! command -v cloudflared &> /dev/null; then
    echo -e "${BLUE}[1/3] 未检测到 cloudflared，正在下载...${NC}"
    
    # 尝试从 Cloudflare 官方下载 (macOS arm64/M1/M2)
    # 使用 curl -L 跟随重定向，并添加 User-Agent 避免被拦截
    DOWNLOAD_URL="https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-darwin-arm64.tgz"
    
    echo "正在从 $DOWNLOAD_URL 下载..."
    curl -L --user-agent "Mozilla/5.0" --output cloudflared.tgz "$DOWNLOAD_URL"
    
    # 检查是否是 gzip 文件
    if file cloudflared.tgz | grep -q "gzip compressed data"; then
        echo -e "${GREEN}下载成功！正在解压...${NC}"
        tar -xzf cloudflared.tgz
        rm cloudflared.tgz
        chmod +x cloudflared
        # 将其添加到当前路径，方便调用
        export PATH=$PATH:$(pwd)
        CLOUDFLARED_CMD="./cloudflared"
    else
        echo -e "${RED}下载失败，请检查网络或手动下载 cloudflared。${NC}"
        echo "下载地址: https://github.com/cloudflare/cloudflared/releases/latest/download/cloudflared-darwin-arm64"
        exit 1
    fi
else
    echo -e "${GREEN}[1/3] 检测到 cloudflared 已安装。${NC}"
    CLOUDFLARED_CMD="cloudflared"
fi

# 2. 启动 Streamlit (后台运行)
echo -e "${BLUE}[2/3] 正在启动 Streamlit 应用...${NC}"
# 激活虚拟环境 (假设在 ../.venv)
source ../.venv/bin/activate

# 杀死旧的 streamlit 进程 (防止端口冲突)
pkill -f "streamlit run app.py" || true

# 启动并记录日志
nohup streamlit run app.py --server.port 8501 --server.address 0.0.0.0 > streamlit.log 2>&1 &
STREAMLIT_PID=$!

echo "Streamlit 已在后台启动 (PID: $STREAMLIT_PID)"
echo "等待 5 秒确保启动完成..."
sleep 5

# 3. 启动 Cloudflare Tunnel
echo -e "${BLUE}[3/3] 正在建立公网隧道...${NC}"
echo -e "${GREEN}=== 请复制下方的 trycloudflare.com 链接发给别人 ===${NC}"

# 启动隧道并显示输出
# 使用 --url http://localhost:8501 将本地端口暴露
$CLOUDFLARED_CMD tunnel --url http://localhost:8501
