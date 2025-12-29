# 校园智能资料检索系统 - 深度技术解析与项目报告指南

> **使用说明**：本大纲深入到了代码实现细节与技术原理，专为撰写长篇报告（10000字+）与应对技术答辩设计。请将文中的技术参数（如 Chunk Size、Embedding 维度）作为你“亲手实践”的证据。

---

## （一）研究目的
### 1. 现实痛点
- **信息孤岛效应**：校园内教务通知（PDF）、课程课件（PPT/Word）、规章制度（TXT）分散在不同系统，缺乏统一入口。
- **关键词搜索的局限**：传统搜索只能匹配“奖学金”，无法回答“我绩点3.5能申请什么奖学金？”这类需要语义理解和逻辑推理的问题。
- **生成式 AI 的幻觉**：直接询问 ChatGPT 容易产生“一本正经胡说八道”的幻觉，缺乏本地知识依据。

### 2. 研究目标
- **构建垂直领域知识库**：实现对非结构化文档（PDF/Docx/TXT）的自动化解析与向量化存储。
- **实现“有据可依”的回答**：基于 RAG（检索增强生成）架构，强制 LLM 在回答时引用原文片段，确保准确性。
- **多模态交互体验**：不仅支持文本问答，还集成文生图能力，用于辅助生成活动海报、封面素材等校园场景。

---

## （二）研究内容
### 1. 多源异构文档处理管线 (ETL Pipeline)
- **文档加载 (Loader)**：使用 `PyPDFLoader` 处理 PDF，`Docx2txtLoader` 处理 Word，解决格式兼容性问题。
- **文本切分 (Chunking)**：
  - 采用 `RecursiveCharacterTextSplitter` 策略。
  - **关键参数**：`chunk_size=1000`（保证语义完整性），`chunk_overlap=200`（保留上下文重叠，防止关键信息在切分处丢失）。
  - **技术考量**：针对中文语境优化分隔符优先级（`\n\n`, `\n`, `。`, `！`）。

### 2. 向量检索与存储系统
- **嵌入模型 (Embedding)**：
  - 选用 `sentence-transformers/all-MiniLM-L6-v2`。
  - **技术指标**：输出 384 维稠密向量，支持 Cosine Similarity（余弦相似度）计算，兼顾速度与精度。
- **向量数据库 (Vector Store)**：
  - **选型 FAISS (Facebook AI Similarity Search)**：相比 ChromaDB，FAISS 的 CPU 版本更轻量，无 SQLite 版本依赖问题，适合 Docker 容器化部署。
  - **索引类型**：使用 `IndexFlatL2`（欧氏距离精确搜索）或 `IndexIVFFlat`（倒排索引加速），在小规模数据集（<10万文档）下实现毫秒级响应。

### 3. 生成式 AI 应用开发
- **RAG 链式架构**：基于 LangChain LCEL (LangChain Expression Language) 构建。
  - `Retriever`（检索器）：配置 `search_kwargs={"k": 3}`，每次召回最相关的 3 个片段。
  - `PromptTemplate`（提示工程）：设计严格的 System Prompt，“请仅根据提供的上下文回答，不要编造”。
- **多模态图像生成**：
  - 集成 Bing Image Creator (DALL-E 3 核心)。
  - **技术难点攻克**：通过 Cookie 注入与 Session 保持，绕过无 API 接口的限制，实现免费的高质量绘图。

---

## （三）国、内外研究现状和发展动态
### 1. 检索增强生成 (RAG) 的演进
- **Naive RAG**：传统的“检索-生成”两步走（本项目当前阶段）。
- **Advanced RAG**：引入重排序 (Re-ranking)、查询重写 (Query Rewriting) 等优化手段（作为本项目未来展望）。
- **发展趋势**：从单纯的文本 RAG 向 Multimodal RAG（图文检索）发展。

### 2. 向量数据库技术
- **现状**：从通用的 ES (Elasticsearch) 转向专用的 Milvus, Pinecone, Weaviate。
- **本项目定位**：采用嵌入式库 (FAISS) 而非独立服务，展示了在资源受限环境（如个人电脑、边缘设备）下的轻量化解决方案。

---

## （四）创新点与项目特色
### 1. “零成本”高可用架构
- **混合模型调度**：本地 Embedding (免费/隐私) + 远程 LLM API (高性能) 的混合架构，平衡了成本与效果。
- **无服务器公网访问**：利用 **Cloudflare Tunnel (Argo Tunnel)** 技术，无需购买公网 IP 和云服务器，通过 HTTP/2 协议将本地 localhost 服务安全暴露给公网。

### 2. 数据持久化与灾备机制
- **OSS 自动备份**：解决了 Docker 容器/Streamlit Cloud 重启后数据丢失的问题。每次上传文件自动同步至阿里云 OSS，系统启动时自动拉取恢复。
- **Session 级隔离**：利用 Streamlit `st.session_state` 实现轻量级的用户会话隔离，防止多用户同时访问时的上下文串扰。

### 3. 工程化细节
- **环境自适应**：代码自动检测运行环境（MacOS/Linux），动态调整依赖路径（如 sqlite3 的处理）。
- **依赖瘦身**：通过移除 `chromadb` 等重型依赖，将 Docker 镜像体积控制在合理范围，提升构建速度。

---

## （五）技术路线、解决的问题及成果
### 1. 技术栈深度解析
| 模块 | 技术选型 | 核心作用 |
| :--- | :--- | :--- |
| **前端** | Streamlit | 快速构建响应式 Web UI，支持 Python 原生交互 |
| **编排** | LangChain | 统一 LLM 接口，封装 RAG 流程，提供 Memory 组件 |
| **向量** | FAISS | 高性能向量索引构建与检索 |
| **模型** | OpenAI 协议 | 兼容 SiliconFlow/DeepSeek 等多种下游模型提供商 |
| **存储** | Aliyun OSS | 非结构化数据的云端持久化存储 |
| **部署** | Docker | 环境一致性封装，解决 "It works on my machine" 问题 |

### 2. 关键问题解决 (Troubleshooting)
- **问题**：`pysqlite3` 在某些 Linux 发行版缺失导致 ChromaDB 崩溃。
  - **解决**：迁移至纯内存/文件依赖的 FAISS，移除对系统级 SQLite 的强依赖。
- **问题**：HuggingFace 模型下载在国内网络超时。
  - **解决**：配置 `HF_ENDPOINT` 环境变量指向镜像站，并实现本地模型缓存机制。
- **问题**：Bing 绘图接口的反爬虫限制。
  - **解决**：实现 Cookie 轮询机制与 User-Agent 伪装。

---

## （六）项目功能展示 (建议配图说明)
1.  **知识库构建**：
    - 截图：文件上传进度条 -> 解析成功提示 -> 侧边栏显示“知识库已更新”。
    - *知识点*：展示 Streamlit 的 `st.file_uploader` 与后端 Loader 的联动。
2.  **精准问答**：
    - 截图：用户提问 -> 系统思考中 (Spinner) -> 返回答案 -> **折叠显示引用源 (Source Documents)**。
    - *知识点*：体现 RAG 的核心价值——可解释性（Explainability）。
3.  **创意工坊**：
    - 截图：输入提示词 -> 生成 4 张预览图 -> 点击下载。
    - *知识点*：展示异步任务处理与多媒体资源渲染。

---

## （七）项目演示
### 1. 部署架构
- **本地环境**：Mac/Windows + Python 3.11 + Virtualenv。
- **公网环境**：`cloudflared` 守护进程 -> 建立加密隧道 -> Cloudflare Edge Network -> 用户浏览器。

### 2. 演示脚本
1.  **初始化**：展示 `docker-compose up` 或 `run.sh` 启动过程，日志中显示向量模型加载耗时。
2.  **上传**：上传《校规校纪.pdf》。
3.  **提问**：
    - 问：“考试作弊怎么处理？”
    - 答：（引用《校规》第X章）“根据规定，作弊将被记过...”
4.  **生成**：
    - 指令：“画一张期末考试加油的海报，卡通风格。”
    - 结果：展示生成的图片。

---

## 附录：核心代码片段 (用于报告粘贴)
- **文档切分逻辑**：
  ```python
  text_splitter = RecursiveCharacterTextSplitter(
      chunk_size=1000,
      chunk_overlap=200,
      separators=["\n\n", "\n", " ", ""]
  )
  ```
- **RAG 检索链定义**：
  ```python
  qa_chain = RetrievalQA.from_chain_type(
      llm=llm,
      retriever=vector_store.as_retriever(search_kwargs={"k": 3}),
      chain_type_kwargs={"prompt": PROMPT}
  )
  ```
