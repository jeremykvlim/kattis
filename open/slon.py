a = input()
p, m = map(int, input().split())
b, c = [eval(a) for x in (0, 1)]
print(next(x for x in range(m) if ((c - b) * x + b) % m == p))