
import random
import math
import time

def run_ex2():
    print("\n--- Ex 2: Estimate Pi using integral of sqrt(1-x^2) ---")
    # Integral 0 to 1 of sqrt(1-x^2) is pi/4.
    # We estimate this area.
    # Method: Mean Value Method. I = (b-a) * mean(f(x))
    # f(x) = sqrt(1-x^2), a=0, b=1.
    
    ns = [1000, 10000, 100000, 1000000]
    true_pi = math.pi
    
    for n in ns:
        sum_f = 0
        for _ in range(n):
            x = random.random()
            sum_f += math.sqrt(1 - x**2)
        
        integral_est = sum_f / n
        pi_est = integral_est * 4
        error = abs(pi_est - true_pi)
        print(f"n={n}: Pi_est={pi_est:.6f}, Error={error:.6f}")

def run_ex3():
    print("\n--- Ex 3: Probabilistic Integration of f(x) ---")
    
    def probabilistic_integrate(a, b, c, d, n, f):
        # Hit or Miss
        # Rectangle [a,b] x [c,d]
        # Count points under f(x) (assuming f(x) >= c)
        # Actually, standard Hit-or-Miss handles f(x) in [c,d].
        # If point (x,y) is below f(x), count it?
        # More precisely: if c <= y <= f(x), count +1.
        # If f(x) <= y <= c (negative area), count -1?
        # Assuming f(x) >= 0 and c=0 for simplicity of standard area, but problem says [c,d].
        # Let's assume we count points (x,y) such that y <= f(x).
        # Area = (count / n) * (b-a) * (d-c) + Base_Area?
        # Standard Hit-or-Miss:
        # Generate x in [a,b], y in [c,d].
        # If y <= f(x), hit.
        # This calculates area under curve bounded by y=c? 
        # Usually it calculates area of region defined by y <= f(x).
        # If we want integral f(x)dx, and we know c <= f(x) <= d.
        # Integral = Area_under_curve = Area_rectangle * (hits/n) + c*(b-a) ?
        # No, if y is in [c,d], and we count y <= f(x).
        # The region y <= f(x) inside the box [a,b]x[c,d] corresponds to integral f(x) - c*(b-a).
        # So Integral = (hits/n)*(b-a)*(d-c) + c*(b-a).
        
        hits = 0
        for _ in range(n):
            x = random.uniform(a, b)
            y = random.uniform(c, d)
            if y <= f(x):
                hits += 1
        
        area_box = (b - a) * (d - c)
        integral = (hits / n) * area_box + c * (b - a)
        return integral

    # Test function: f(x) = x^2, a=0, b=1, c=0, d=1. Integral = 1/3.
    def f_test(x):
        return x**2
    
    n = 100000
    res = probabilistic_integrate(0, 1, 0, 1, n, f_test)
    print(f"Int(x^2, 0, 1): Est={res:.6f}, True={1/3:.6f}")
    
    # Test function 2: f(x) = sin(x), a=0, b=pi, c=0, d=1. Integral = 2.
    res2 = probabilistic_integrate(0, math.pi, 0, 1, n, math.sin)
    print(f"Int(sin(x), 0, pi): Est={res2:.6f}, True={2.0:.6f}")

def run_ex5():
    print("\n--- Ex 5: Probabilistic Counting (Morris) ---")
    # Morris Algorithm:
    # Initialize X = 0.
    # On event: X = X + 1 with prob 1/(2^X).
    # Estimate n = 2^X - 1.
    
    def morris_simulate(n_events):
        X = 0
        for _ in range(n_events):
            if random.random() < 1.0 / (2**X):
                X += 1
        return 2**X - 1
    
    targets = [100, 1000, 10000, 100000]
    for t in targets:
        # Run multiple times to get average
        trials = 10
        estimates = []
        for _ in range(trials):
            estimates.append(morris_simulate(t))
        avg_est = sum(estimates) / trials
        print(f"True n={t}, Avg Est={avg_est:.2f}, Estimates={estimates}")

def run_ex7():
    print("\n--- Ex 7: Search Ordered List (Sherwood vs Deterministic) ---")
    # Simulation of searching in a list.
    # Assuming "Jump Search" context (step sqrt(n)).
    # Deterministic: Start at 0, jump k, 2k...
    # Sherwood: Start at random index i.
    # Wait, simple Sherwood for sorted list usually means:
    # Pick random index i. Compare x with A[i].
    # If x < A[i], search left. If x > A[i], search right.
    # This effectively makes it like Randomized Binary Search or just a random jump.
    # But the slide mentions "Deterministic loop count sqrt(n)".
    # This implies the structure is a linked list where we added "jump pointers" or similar?
    # Or simply: We want to find x in sorted array A.
    # Let's simulate:
    # Data: Array 0..n-1.
    # Cost model: Accessing A[i] costs 1.
    # Deterministic Jump Search (step sqrt(n)):
    # Check 0, k, 2k... until A[mk] > x. Then linear search from (m-1)k.
    # Sherwood: Pick random start offset 's' in [0, k-1]? 
    # Or pick random pivot?
    # Given the slide mentions "l + n/l", and "l=sqrt(n)", it's definitely Jump Search.
    # Sherwood modification: Instead of fixed jumps 0, k, 2k...
    # Maybe start at random index 'start' and jump 'start, start+k, ...'?
    # Let's try that. Random offset.
    
    n = 10000
    arr = list(range(n)) # A[i] = i
    target = 8888
    
    step = int(math.sqrt(n))
    
    # Deterministic Jump Search
    def jump_search_det(arr, x, step):
        comparisons = 0
        prev = 0
        curr = 0
        # Jump
        while curr < len(arr) and arr[curr] < x:
            comparisons += 1
            prev = curr
            curr += step
        
        # Linear
        comparisons += 1 # Check arr[curr] >= x condition from loop
        # Actually loop check counts.
        
        # Linear search in block
        idx = prev
        while idx < min(curr, len(arr)):
            comparisons += 1
            if arr[idx] == x:
                return idx, comparisons
            idx += 1
        return -1, comparisons

    # Sherwood Jump Search (Random Start)
    def jump_search_sherwood(arr, x, step):
        comparisons = 0
        start_offset = random.randint(0, step - 1)
        prev = 0 # Should be start_offset?
        # If we start at start_offset, we might miss elements before it?
        # Usually Sherwood transforms the instance.
        # Here, maybe we treat the array as circular or we just shift the grid?
        # Or maybe we just pick a random pivot first?
        # Let's assume "Random Start" means we check indices: r, r+k, r+2k...
        # But we need to cover the whole array.
        # If we start at r, we check r, r+k...
        # If target < A[r], we check 0..r?
        # Let's implement: Pick random pivot p. If x < A[p], search 0..p. Else p..n.
        # Then use Jump Search?
        # That's just one random cut.
        # Let's stick to the "Random Offset" idea but handle boundaries.
        # Actually, the simplest Sherwood for a list is:
        # Pick random i. If A[i] == x found.
        # Else if A[i] < x, search right.
        # But that's not Jump Search.
        # Let's implement the "Random Offset Jump Search":
        # Check indices: s, s+k, s+2k...
        # Once we bracket x in [s+mk, s+(m+1)k], linear search.
        # Also need to check [0, s] if x < A[s].
        
        s = random.randint(0, step - 1)
        curr = s
        prev = 0
        
        # Check if target is before s
        if s < len(arr):
            comparisons += 1
            if arr[s] > x:
                # Search 0 to s
                idx = 0
                while idx < s:
                    comparisons += 1
                    if arr[idx] == x: return idx, comparisons
                    idx += 1
                return -1, comparisons
        
        # Jump
        while curr < len(arr) and arr[curr] < x:
            comparisons += 1
            prev = curr
            curr += step
            
        # Linear
        idx = prev
        while idx < min(curr, len(arr)):
            comparisons += 1
            if arr[idx] == x:
                return idx, comparisons
            idx += 1
        return -1, comparisons

    # Run comparison
    d_comps = []
    s_comps = []
    
    # Test for random targets
    for _ in range(100):
        t = random.randint(0, n-1)
        _, dc = jump_search_det(arr, t, step)
        _, sc = jump_search_sherwood(arr, t, step)
        d_comps.append(dc)
        s_comps.append(sc)
        
    print(f"Avg Comparisons (Deterministic): {sum(d_comps)/len(d_comps)}")
    print(f"Avg Comparisons (Sherwood): {sum(s_comps)/len(s_comps)}")

def run_ex9():
    print("\n--- Ex 9: N-Queens StepVegas Optimization ---")
    # Find optimal k (StepVegas) for n=12..15 (20 is too slow for quick script)
    
    def solve_n_queens(n, k_vegas):
        # Las Vegas part: Place k queens randomly
        board = [-1] * n # board[row] = col
        cols = set()
        diag1 = set()
        diag2 = set()
        
        # Vegas
        for row in range(k_vegas):
            available = []
            for col in range(n):
                if col not in cols and (row - col) not in diag1 and (row + col) not in diag2:
                    available.append(col)
            
            if not available:
                return False # Failed
            
            col = random.choice(available)
            board[row] = col
            cols.add(col)
            diag1.add(row - col)
            diag2.add(row + col)
            
        # Deterministic Backtracking for rest
        def backtrack(row):
            if row == n:
                return True
            
            for col in range(n):
                if col not in cols and (row - col) not in diag1 and (row + col) not in diag2:
                    board[row] = col
                    cols.add(col)
                    diag1.add(row - col)
                    diag2.add(row + col)
                    
                    if backtrack(row + 1):
                        return True
                    
                    cols.remove(col)
                    diag1.remove(row - col)
                    diag2.remove(row + col)
                    board[row] = -1
            return False

        return backtrack(k_vegas)

    # Measure time
    ns = [12, 13, 14] # Limit to 14 for speed in this environment
    for n in ns:
        print(f"Testing n={n}...")
        best_k = -1
        min_time = float('inf')
        
        # Test k from 0 to n
        # Usually optimal is around n/2 or slightly more
        for k in range(0, n+1):
            start = time.time()
            success_count = 0
            trials = 0
            # Run until 1 success or timeout?
            # We want average time to find a solution.
            # Time = (Time_per_trial) / (Prob_success) ?
            # Since Vegas can fail, if it fails we restart.
            # Total Time = Expected number of trials * Time per trial.
            # Expected trials = 1/p.
            # So we run multiple trials to estimate p and avg time per trial.
            
            # Let's run a fixed number of attempts (e.g. 50) and see how many succeed and total time.
            # If k is high, p is low.
            
            t_total = 0
            successes = 0
            LIMIT = 20 # trials
            
            for _ in range(LIMIT):
                t0 = time.time()
                res = solve_n_queens(n, k)
                t1 = time.time()
                t_total += (t1 - t0)
                if res:
                    successes += 1
            
            if successes > 0:
                avg_time = t_total / successes # This is effectively time per success
                # Wait, if we fail, we wasted time.
                # Total time to get 1 success = (Total time spent on all trials) / (Number of successes)
                metric = t_total / successes
            else:
                metric = float('inf')
            
            # print(f"  k={k}, Time/Sol={metric:.5f}s (Success Rate {successes}/{LIMIT})")
            
            if metric < min_time:
                min_time = metric
                best_k = k
        
        print(f"Best k for n={n} is {best_k} (Time: {min_time:.5f}s)")

def run_ex10():
    print("\n--- Ex 10: Miller-Rabin Error Rate ---")
    
    def is_prime_deterministic(n):
        if n < 2: return False
        for i in range(2, int(math.sqrt(n)) + 1):
            if n % i == 0:
                return False
        return True
    
    def miller_rabin(n, k=1):
        # k rounds.
        if n < 2: return False
        if n == 2 or n == 3: return True
        if n % 2 == 0: return False
        
        d = n - 1
        s = 0
        while d % 2 == 0:
            d //= 2
            s += 1
            
        for _ in range(k):
            a = random.randint(2, n - 2)
            x = pow(a, d, n)
            if x == 1 or x == n - 1:
                continue
            for _ in range(s - 1):
                x = pow(x, 2, n)
                if x == n - 1:
                    break
            else:
                return False # Composite
        return True # Probably prime
    
    # Check 100 to 10000
    errors = 0
    total_composites = 0
    
    for i in range(100, 10001):
        truth = is_prime_deterministic(i)
        mr = miller_rabin(i, k=1) # 1 round
        
        if not truth:
            total_composites += 1
            if mr: # False Positive
                errors += 1
                # print(f"Error: {i} is composite but MR says prime")
    
    print(f"Range 100-10000. Total Composites: {total_composites}. False Positives (1 round): {errors}")
    print(f"Error Rate: {errors/total_composites:.6f}")

if __name__ == "__main__":
    run_ex2()
    run_ex3()
    run_ex5()
    run_ex7()
    run_ex9()
    run_ex10()
