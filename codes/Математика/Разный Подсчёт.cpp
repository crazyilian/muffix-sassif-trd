// f(n, K) --- перестановки длины n по числу инверсий.
// f(n, K, r) --- бинарные строки длины n с r единицами (0 <= r <= n).
// f(n, K, r)[k] --- число способов выбрать $r$ различных чисел
// из $1,2,\ldots,n$ с суммой $k+r(r+1)/2$.
// f(n+r-1, K, r)[k] --- число способов выбрать $r$ чисел с повторами
// из $1,2,\ldots,n$ с суммой $k+r$ (порядок не важен!).
// Возвращает коэффициенты 0..K. $O(K\log K)$ времени, $O(K)$ памяти.
vector<int> f(ll n, int K, ll r = -1) {
  if (r >= 0) r = min(r, n - r);
  vector<int> a(K + 1);
  if (K == 0 || n <= 1 || r == 0) {
    a[0] = 1;
    return a;
  }
  vector<int> iv(K + 1, 1);
  for (int i = 2; i <= K; ++i)
    iv[i] = MOD - mul(MOD / i, iv[MOD % i]);
  auto factors = [&](ll lo, ll hi, int c) {
    c = (c % MOD + MOD) % MOD;
    for (ll d = lo; d <= min(hi, (ll)K); ++d)
      for (int t = 1; t <= K / d; ++t)
        a[d * t] = sub(a[d * t], mul(c, iv[t]));
  };
  if (r < 0) {
    factors(1, 1, -(int)(n % MOD));
    factors(1, n, 1);
  } else {
    factors(1, r, -1);
    factors(n - r + 1, n, 1);
  }
  return exp(a, K + 1);
}
