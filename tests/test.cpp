module;

#include <catch2/catch_test_macros.hpp>
import cleaner;

TEST_CASE("PESEL validation", "[pesel][validators]"){
    CHECK(is_valid_pesel("44051401359") == true);  // Poprawny PESEL
    CHECK(is_valid_pesel("44051401358") == false); // Zła cyfra kontrolna
    CHECK(is_valid_pesel("12345") == false); // Zła długość
}

TEST_CASE("PESEL validation", "[ipv4][validators]"){
    CHECK(is_valid_ipv4("1.1.1.1") == true);
    CHECK(is_valid_ipv4("256.1.1.1") == false);
    CHECK(is_valid_ipv4("128.43.67.0") == true);
    CHECK(is_valid_ipv4("12843.67.0") == false);
    CHECK(is_valid_ipv4("12843.67.0.") == false);
    CHECK(is_valid_ipv4("12843.67.0.1") == false);
    CHECK(is_valid_ipv4("128.a.67.0") == false);
}