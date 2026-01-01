#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
提取所有PDF文件的内容并整理题目
"""

import PyPDF2
import os

def extract_pdf_pages(pdf_path, page_numbers=None):
    """
    提取PDF的指定页面内容
    pdf_path: PDF文件路径
    page_numbers: 要提取的页码列表（从1开始），None表示提取所有页
    """
    results = {}

    with open(pdf_path, 'rb') as file:
        pdf_reader = PyPDF2.PdfReader(file)
        total_pages = len(pdf_reader.pages)

        if page_numbers is None:
            page_numbers = range(1, total_pages + 1)

        for page_num in page_numbers:
            if page_num <= total_pages:
                page = pdf_reader.pages[page_num - 1]
                text = page.extract_text()
                results[page_num] = text
            else:
                results[page_num] = f"[页码超出范围：文件只有{total_pages}页]"

    return results

# 输出markdown内容
markdown_content = """# 算法设计作业题目整理

## 第一次作业：板书2的思考题+板书2Ex

### 来源：板书2-safety.pdf

"""

print("="*80)
print("第一次作业：板书2-safety.pdf")
print("="*80)

# 提取板书2的所有内容
pdf_path = "板书2-safety.pdf"
if os.path.exists(pdf_path):
    pages = extract_pdf_pages(pdf_path)
    print(f"\n文件共有 {len(pages)} 页\n")

    for page_num, content in sorted(pages.items()):
        print(f"\n--- 第 {page_num} 页 ---")
        print(content)
        print("\n")
        markdown_content += f"\n#### 第 {page_num} 页\n\n```\n{content}\n```\n\n"
else:
    print(f"文件不存在: {pdf_path}")
    markdown_content += "\n[PDF文件不存在]\n\n"

# 第二次作业
markdown_content += """
---

## 第二次作业：ch33-p9(EX)

### 来源：ch33.pdf 第9页

"""

print("\n" + "="*80)
print("第二次作业：ch33.pdf 第9页")
print("="*80)

pdf_path = "ch33.pdf"
if os.path.exists(pdf_path):
    pages = extract_pdf_pages(pdf_path, [9])
    for page_num, content in pages.items():
        print(f"\n--- 第 {page_num} 页 ---")
        print(content)
        markdown_content += f"\n```\n{content}\n```\n\n"
else:
    print(f"文件不存在: {pdf_path}")
    markdown_content += "\n[PDF文件不存在]\n\n"

# 第三次作业
markdown_content += """
---

## 第三次作业：ch33-p30(EX2.1, EX2.3, EX2.4, EX2.5)

### 来源：ch33.pdf 第30页

"""

print("\n" + "="*80)
print("第三次作业：ch33.pdf 第30页")
print("="*80)

if os.path.exists(pdf_path):
    pages = extract_pdf_pages(pdf_path, [30])
    for page_num, content in pages.items():
        print(f"\n--- 第 {page_num} 页 ---")
        print(content)
        markdown_content += f"\n```\n{content}\n```\n\n"

# 第四次作业
markdown_content += """
---

## 第四次作业：ch34-p9(EX3.1, EX3.2)

### 来源：ch34.pdf 第9页

"""

print("\n" + "="*80)
print("第四次作业：ch34.pdf 第9页")
print("="*80)

pdf_path = "ch34.pdf"
if os.path.exists(pdf_path):
    pages = extract_pdf_pages(pdf_path, [9])
    for page_num, content in pages.items():
        print(f"\n--- 第 {page_num} 页 ---")
        print(content)
        markdown_content += f"\n```\n{content}\n```\n\n"
else:
    print(f"文件不存在: {pdf_path}")
    markdown_content += "\n[PDF文件不存在]\n\n"

# 第五次作业
markdown_content += """
---

## 第五次作业：ch35-P39(EX3.9)

### 来源：ch35.pdf 第39页

"""

print("\n" + "="*80)
print("第五次作业：ch35.pdf 第39页")
print("="*80)

pdf_path = "ch35.pdf"
if os.path.exists(pdf_path):
    pages = extract_pdf_pages(pdf_path, [39])
    for page_num, content in pages.items():
        print(f"\n--- 第 {page_num} 页 ---")
        print(content)
        markdown_content += f"\n```\n{content}\n```\n\n"
else:
    print(f"文件不存在: {pdf_path}")
    markdown_content += "\n[PDF文件不存在]\n\n"

# 保存markdown文件
output_file = "作业题目整理.md"
with open(output_file, 'w', encoding='utf-8') as f:
    f.write(markdown_content)

print("\n" + "="*80)
print(f"✓ 所有题目已整理到文件: {output_file}")
print("="*80)
