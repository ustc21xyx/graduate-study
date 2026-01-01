#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
提取PPT和PDF中的练习题目
"""

from pptx import Presentation
import PyPDF2
import os
import re

def extract_ppt_text(ppt_path):
    """提取PPT中的所有文本内容"""
    prs = Presentation(ppt_path)
    text_content = []

    for slide_num, slide in enumerate(prs.slides, 1):
        slide_text = f"\n{'='*60}\nSlide {slide_num}\n{'='*60}\n"
        shapes_text = []

        for shape in slide.shapes:
            if hasattr(shape, "text"):
                if shape.text.strip():
                    shapes_text.append(shape.text)

        if shapes_text:
            slide_text += "\n".join(shapes_text)
            text_content.append(slide_text)

    return "\n".join(text_content)

def extract_pdf_text(pdf_path):
    """提取PDF中的所有文本内容"""
    text_content = []

    with open(pdf_path, 'rb') as file:
        pdf_reader = PyPDF2.PdfReader(file)
        for page_num, page in enumerate(pdf_reader.pages, 1):
            text = page.extract_text()
            if text.strip():
                text_content.append(f"\n{'='*60}\nPage {page_num}\n{'='*60}\n{text}")

    return "\n".join(text_content)

def find_exercises(text, keywords):
    """在文本中查找包含特定关键词的部分"""
    results = []
    lines = text.split('\n')

    for i, line in enumerate(lines):
        for keyword in keywords:
            if keyword.lower() in line.lower():
                # 获取上下文（前后5行）
                start = max(0, i-2)
                end = min(len(lines), i+10)
                context = '\n'.join(lines[start:end])
                results.append(f"\n找到关键词 '{keyword}':\n{context}\n{'-'*60}")
                break

    return '\n'.join(results) if results else "未找到匹配内容"

# 处理文件
print("开始处理文件...\n")

# 第一次作业：板书2的思考题+板书2Ex
print("\n" + "="*80)
print("第一次作业：板书2-safety.pdf")
print("="*80)
pdf_text = extract_pdf_text("板书2-safety.pdf")
print("\n板书2 完整内容：")
print(pdf_text)

# 第二次作业：ch33-p9(EX)
print("\n" + "="*80)
print("第二次作业：ch33.ppt - 查找第9页的EX")
print("="*80)
prs = Presentation("ch33.ppt")
if len(prs.slides) >= 9:
    slide = prs.slides[8]  # 第9页（索引从0开始）
    print(f"\n第9页内容：")
    for shape in slide.shapes:
        if hasattr(shape, "text"):
            print(shape.text)

# 第三次作业：ch33-p30(EX2.1, EX2.3, EX2.4, EX2.5)
print("\n" + "="*80)
print("第三次作业：ch33.ppt - 查找第30页的EX2.1, EX2.3, EX2.4, EX2.5")
print("="*80)
if len(prs.slides) >= 30:
    slide = prs.slides[29]  # 第30页
    print(f"\n第30页内容：")
    for shape in slide.shapes:
        if hasattr(shape, "text"):
            print(shape.text)

# 第四次作业：ch34-p9(EX3.1, EX3.2)
print("\n" + "="*80)
print("第四次作业：ch34.ppt - 查找第9页的EX3.1, EX3.2")
print("="*80)
prs34 = Presentation("ch34.ppt")
if len(prs34.slides) >= 9:
    slide = prs34.slides[8]  # 第9页
    print(f"\n第9页内容：")
    for shape in slide.shapes:
        if hasattr(shape, "text"):
            print(shape.text)

# 第五次作业：ch35-P39(EX3.9)
print("\n" + "="*80)
print("第五次作业：ch35.ppt - 查找第39页的EX3.9")
print("="*80)
prs35 = Presentation("ch35.ppt")
if len(prs35.slides) >= 39:
    slide = prs35.slides[38]  # 第39页
    print(f"\n第39页内容：")
    for shape in slide.shapes:
        if hasattr(shape, "text"):
            print(shape.text)

print("\n\n处理完成！")
