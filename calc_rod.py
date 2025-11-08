from sympy import symbols, solve, Eq, sqrt

a = symbols('a')
aa = symbols('aa')
b = symbols('b')
c = symbols('c')
cc = symbols('cc')
d = symbols('d')
e = symbols('e')

eq1 = Eq(a - aa,7)
eq2 = Eq(a*a + b*b, c*c)
eq3 = Eq(aa*aa + b*b, cc*cc)
eq4 = Eq(d, c - e/2)
eq5 = Eq(d, cc + e/2)

aa_solve = solve(eq1, aa)[0]

print(f"aa: {aa_solve}")

eq45 = Eq(eq4.lhs - eq5.lhs, eq4.rhs - eq5.rhs)

cc_solve = solve(eq45, cc)[0]

print(f"cc: {cc_solve}")

eq3_subs = eq3.subs({aa: aa_solve, cc: cc_solve})

eq8 = Eq(eq3_subs.lhs - eq2.lhs, eq3_subs.rhs - eq2.rhs)
eq8 = eq8.simplify()

eq8 = eq8.subs({c: sqrt(a*a + b*b)})

b_input = 10
e_input = 4.5

eq8 = eq8.subs({b: b_input, e: e_input})

print(f"eq8: {eq8}")

a_result = solve(eq8, a)

print(f"a: {a_result}")

c_result = solve(eq2.subs({a: a_result[0], b: b_input}), c)

print(f"c: {c_result[1]}")

d_result = solve(eq4.subs({a: a_result[0], b: b_input, c: c_result[1], e: e_input}), d)

print(f"d: {d_result}")