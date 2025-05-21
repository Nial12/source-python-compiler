def fork(n,k):
 print(n)
 print(k)
 if n <= 0 or k <= 0:
  return [-1]
 else:
  return [n]*k + [-2] + fork(k - 1, n -2)
 print("Tu ne me verras pas")
print(fork(5, 3))

# # Je ne suis pas là
# l = [True, False, "Nyaaa", 2, [None]]
# # print(l)
# for u in l:
#  print(u + u)
# l[4][0] = l[1]
# print(l)
# l = 5
# print(l)
# def f1():
#  def f2():
#   return "La formule 2 c'est bien"
#  print(f2())
# f1()
