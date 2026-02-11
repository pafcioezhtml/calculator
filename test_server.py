import pytest
from fastapi.testclient import TestClient
from server import app

client = TestClient(app)


def get(expr: str) -> dict:
    return client.get("/calc", params={"expr": expr}).json()


# --- Basic arithmetic ---

class TestBasicArithmetic:
    def test_addition(self):
        assert get("2 + 3") == {"result": "5"}

    def test_subtraction(self):
        assert get("10 - 4 * 2") == {"result": "2"}

    def test_multiplication(self):
        assert get("3 * 7") == {"result": "21"}

    def test_division_exact(self):
        assert get("100 / 4") == {"result": "25"}

    def test_division_decimal(self):
        r = get("10 / 3")
        assert "result" in r
        assert r["result"].startswith("3.333")

    def test_modulo(self):
        assert get("7 % 3") == {"result": "1"}

    def test_parentheses(self):
        assert get("2 + 3 * (4 - 1)") == {"result": "11"}

    def test_nested_parentheses(self):
        assert get("((2 + 3) * ((4 - 1) + (5 - 2)))") == {"result": "30"}

    def test_negative_result(self):
        assert get("3 - 10") == {"result": "-7"}


# --- Exponentiation ---

class TestExponentiation:
    def test_power(self):
        assert get("2 ** 3") == {"result": "8"}

    def test_power_right_assoc(self):
        assert get("3 ** 2 ** 2") == {"result": "81"}

    def test_power_large(self):
        assert get("2 ** 100") == {"result": "1267650600228229401496703205376"}


# --- Factorial ---

class TestFactorial:
    def test_small_factorial(self):
        assert get("5!") == {"result": "120"}

    def test_medium_factorial(self):
        assert get("20!") == {"result": "2432902008176640000"}

    def test_large_factorial(self):
        r = get("100!")
        assert "result" in r
        assert r["result"].startswith("9332621544")
        assert r["result"].endswith("0000000000")


# --- Postfix operators ---

class TestPostfix:
    def test_increment(self):
        assert get("5++") == {"result": "6"}

    def test_decrement(self):
        assert get("5--") == {"result": "4"}


# --- Constants and functions ---

class TestFunctions:
    def test_pi(self):
        r = get("pi")
        assert "result" in r
        assert r["result"].startswith("3.14159")

    def test_e(self):
        r = get("e")
        assert "result" in r
        assert r["result"].startswith("2.718")

    def test_sin(self):
        r = get("sin(pi / 2)")
        assert "result" in r
        assert abs(float(r["result"]) - 1.0) < 1e-9

    def test_cos(self):
        assert get("cos(0)") == {"result": "1"}

    def test_abs(self):
        assert get("abs(-42)") == {"result": "42"}

    def test_sqrt(self):
        assert get("sqrt(144)") == {"result": "12"}

    def test_log(self):
        r = get("log(e)")
        assert "result" in r
        assert abs(float(r["result"]) - 1.0) < 1e-9

    def test_nested_functions(self):
        assert get("sqrt(abs(-9))") == {"result": "3"}


# --- BigInt operations ---

class TestBigInt:
    def test_factorial_division(self):
        assert get("100! / 99!") == {"result": "100"}

    def test_factorial_mod(self):
        assert get("100! % 97") == {"result": "0"}

    def test_bigint_add(self):
        r = get("100! + 1")
        assert "result" in r
        assert r["result"].endswith("0000000001")

    def test_bigint_sub(self):
        r = get("100! - 1")
        assert "result" in r
        assert r["result"].endswith("9999999999")

    def test_abs_big_zero(self):
        assert get("abs(100! - 100!)") == {"result": "0"}


# --- Error cases ---

class TestErrors:
    def test_unknown_identifier(self):
        r = get("bad")
        assert "error" in r
        assert "unknown identifier" in r["error"]

    def test_division_by_zero(self):
        r = get("1 / 0")
        assert "error" in r
        assert "division by zero" in r["error"]

    def test_missing_paren(self):
        r = get("(2 + 3")
        assert "error" in r

    def test_sqrt_negative(self):
        r = get("sqrt(-1)")
        assert "error" in r

    def test_unknown_function(self):
        r = get("foo(1)")
        assert "error" in r
        assert "unknown function" in r["error"]


# --- HTTP-level behavior ---

class TestHTTP:
    def test_missing_expr_param(self):
        resp = client.get("/calc")
        assert resp.status_code == 422

    def test_status_200_on_success(self):
        resp = client.get("/calc", params={"expr": "1+1"})
        assert resp.status_code == 200

    def test_status_200_on_calc_error(self):
        resp = client.get("/calc", params={"expr": "bad"})
        assert resp.status_code == 200
        assert "error" in resp.json()

    def test_nonexistent_route(self):
        resp = client.get("/nonexistent")
        assert resp.status_code == 404
