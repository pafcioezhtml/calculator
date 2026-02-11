#!/bin/bash
set +H

echo "=== Silnia ==="
./calc "5!"
./calc "20!"
./calc "100!"

echo "=== 7!! (5040!) - pierwsze 100 znaków ==="
result=$(./calc "7!!")
echo "${result:0:100}..."
echo "Długość: ${#result} cyfr"

echo "=== Duże liczby ==="
./calc "2 ** 100"
./calc "2 ** 1000" | head -c 80
echo "..."

echo "=== Arytmetyka BigInt ==="
./calc "100! + 1"  | tail -c 30
./calc "100! - 1"  | tail -c 30
./calc "100! / 99!"
./calc "100! % 97"

echo "=== Regresja: podstawowe ==="
./calc "2 + 3"
./calc "10 - 4 * 2"
./calc "2 + 3 * (4 - 1)"
./calc "((2 + 3) * ((4 - 1) + (5 - 2)))"
./calc "7 % 3"

echo "=== Regresja: potęgowanie ==="
./calc "2 ** 3"
./calc "3 ** 2 ** 2"

echo "=== Regresja: stałe i funkcje ==="
./calc "pi"
./calc "e"
./calc "sin(pi / 2)"
./calc "cos(0)"
./calc "abs(-42)"
./calc "sqrt(144)"
./calc "log(e)"

echo "=== Regresja: ++/-- ==="
./calc "5++"
./calc "5--"
./calc "5++2" 2>&1

echo "=== Regresja: zagnieżdżone ==="
./calc "sqrt(abs(-9))"
./calc "abs(100! - 100!)"

echo "=== Mix BigInt + double ==="
./calc "100! + pi" 2>&1 | tail -c 40
./calc "10 / 3"
./calc "100! / 99"
