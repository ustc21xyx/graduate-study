
def extract_pages(filename, page_numbers, label):
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read()
        pages = content.split('\f')
        print(f"--- {label} (Total pages: {len(pages)}) ---")
        for p in page_numbers:
            if 1 <= p <= len(pages):
                print(f"=== Page {p} ===")
                print(pages[p-1])
                print("==================")
            else:
                print(f"=== Page {p} NOT FOUND (Max {len(pages)}) ===")
    except Exception as e:
        print(f"Error reading {filename}: {e}")

prob_pages = [20, 23, 24, 36, 54, 67, 77, 82, 146]
extract_pages('prob_algo.txt', prob_pages, 'Probabilistic Algorithms')

approx_pages = [15, 26]
extract_pages('approx_algo_2.txt', approx_pages, 'Approximation Algorithms 2')
