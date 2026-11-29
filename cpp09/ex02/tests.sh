#!/bin/bash
# PmergeMe testleri. "After:" satırının tüm listeyi basmasını bekler ("[...]" ile kısaltma yoksa).
P=${P:-./PmergeMe}
pass=0; fail=0
ok() { pass=$((pass + 1)); printf '  OK    %s\n' "$1"; }
ko() { fail=$((fail + 1)); printf '  FAIL  %s  -> %s\n' "$1" "$2"; }

# Hata beklenen durum: stdout boş, stderr tam "Error", exit code 0 değil, çökme yok.
err() {
	local name="$1"; shift
	local out errout rc
	out=$("$P" "$@" 2>/dev/null); rc=$?
	errout=$("$P" "$@" 2>&1 >/dev/null)
	if [ $rc -gt 128 ] && [ $rc -lt 160 ]; then ko "$name" "CRASH (signal $((rc - 128)))"
	elif [ "$errout" != "Error" ]; then ko "$name" "stderr: '$errout'"
	elif [ -n "$out" ]; then ko "$name" "stdout boş olmalı: '$out'"
	elif [ $rc -eq 0 ]; then ko "$name" "exit code 0"
	else ok "$name"; fi
}

# Geçerli girdi: Before = girdi, After = sort -n, 4 satır, iki Time satırında doğru eleman sayısı.
# Başarısızsa REASON'a sebebi yazar.
check() {
	local out rc before after expect n
	out=$("$P" "$@" 2>&1); rc=$?
	if [ $rc -gt 128 ] && [ $rc -lt 160 ]; then REASON="CRASH (signal $((rc - 128)))"; return 1; fi
	if [ $rc -ne 0 ]; then REASON="exit code $rc: $(printf '%s' "$out" | head -1)"; return 1; fi
	n=$#
	expect=$(printf '%s\n' "$@" | sort -n | tr '\n' ' ' | sed 's/ $//')
	before=$(printf '%s\n' "$out" | grep -m1 '^Before:' | sed 's/^Before:[[:space:]]*//; s/[[:space:]]*$//' | tr -s ' ')
	after=$(printf '%s\n' "$out" | grep -m1 '^After:' | sed 's/^After:[[:space:]]*//; s/[[:space:]]*$//' | tr -s ' ')
	if [ "$(printf '%s\n' "$out" | wc -l)" -ne 4 ]; then REASON="4 satır bekleniyordu"; return 1; fi
	if [ "$before" != "$*" ]; then REASON="Before satırı girdiyle aynı değil"; return 1; fi
	if [ "$after" != "$expect" ]; then REASON="After yanlış sıralı"; return 1; fi
	if ! printf '%s\n' "$out" | grep -q "range of $n elements with std::vector"; then REASON="vector Time satırı yok/eleman sayısı yanlış"; return 1; fi
	if ! printf '%s\n' "$out" | grep -q "range of $n elements with std::deque"; then REASON="deque Time satırı yok/eleman sayısı yanlış"; return 1; fi
	return 0
}
srt() { local name="$1"; shift; if check "$@"; then ok "$name"; else ko "$name" "$REASON"; fi; }

echo "=== HATA ==="
err "argümansız"
err "negatif"            -1 2
err "sıfır"              0 1
err "harf"               1 a 3
err "ondalık"            1.5
err "artı işareti"       +5
err "INT_MAX + 1"        2147483648
err "çok uzun sayı"      99999999999999999999
err "boş argüman"        ""
err "boşluklu tek arg"   "3 5"

echo "=== SIRALAMA ==="
srt "tek eleman"         42
srt "iki eleman"         2 1
srt "konu örneği"        3 5 9 7 4
srt "zaten sıralı"       1 2 3 4 5 6 7 8 9 10
srt "ters sıralı"        10 9 8 7 6 5 4 3 2 1
srt "tekrarlar"          5 3 5 1 3 5 1
srt "hepsi aynı"         7 7 7 7 7
srt "INT_MAX"            2147483647 1 2147483646

echo "=== BOYUT 1..64 (Jacobsthal grup sınırları) ==="
bad=""
for n in $(seq 1 64); do
	check $(shuf -i 1-1000 -n "$n") || bad="$bad $n($REASON)"
done
if [ -z "$bad" ]; then ok "64 boyutun hepsi"; else ko "boyut" "$(echo "$bad" | cut -c1-200)"; fi

echo "=== BÜYÜK ==="
srt "3000 rastgele"      $(shuf -i 1-100000 -n 3000)
srt "3000 tekrarlı"      $(shuf -r -i 1-50 -n 3000)
srt "3001 eleman (tek)"  $(shuf -i 1-100000 -n 3001)

echo "=== 3000 ELEMAN SÜRELERİ ==="
"$P" $(shuf -i 1-100000 -n 3000) 2>&1 | grep '^Time'

echo
echo "Sonuç: $pass geçti, $fail kaldı"
[ $fail -eq 0 ]
