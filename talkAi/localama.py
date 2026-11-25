from langchain_core.prompts import ChatPromptTemplate
from langchain_core.output_parsers import StrOutputParser
import streamlit as st
import os
from dotenv import load_dotenv
load_dotenv()
## Langmith tracking
os.environ["LANGCHAIN_TRACING_V2"]="true"
os.environ["LANGCHAIN_API_KEY"]=os.getenv("LANGCHAIN_API_KEY")

#from langchain_ollama.llms import OllamaLLM
from langchain_community.llms import Ollama
# from langchain_openai import ChatOpenAI###################################################
# os.environ["OPENAI_API_KEY"]=os.getenv("OPENAI_API_KEY")


## Prompt Template
prompt=ChatPromptTemplate.from_messages(
    [
        ("system","You are a helpful assistant. Please response to the user queries"),
        ("user","Question:{question}")
    ]
)
## streamlit framework
st.title('Langchain Demo With LLAMA2 API')
input_text=st.text_input("Search the topic u want")


# ollama LLAma2 LLm 
llm=Ollama(model="qwen3:8b")
#llm=ChatOpenAI(model="gpt-3.5-turbo")#####################################################################


output_parser=StrOutputParser()
chain=prompt|llm|output_parser
if input_text:
    st.write(chain.invoke({"question":input_text}))