def fork(n,k):
 if n <= 0 or k <= 0:
  return [-1]
 else:
  return [n] * k + [-2] + fork(n - 1, k - 2)
 print("Tu ne me verras pas")
print(fork(5, 3))
# Je ne suis pas là
l = [True, False, "Nyaaa", 2, [None]]
print(l)
for u in l:
 print(u + u)
l[4][0] = l[1]
print(l)
l = 5
print(l)
def f1():
 def f2():
  return "La formule 2 c'est bien"
 print(f2())
f1()

def fibo2_aux(n, v):
 if v[n] != 0:
  return v[n]
 else:
  v[n] = fibo2_aux(n - 1, v) + fibo2_aux(n - 2, v)
  return v[n]

def fibo2(n):
 v = [0] * (n + 1)
 v[0] = 1
 v[1] = 1
 return fibo2_aux(n, v)

print(fibo2(5))
