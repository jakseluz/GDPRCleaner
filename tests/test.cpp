module;

#include <catch2/catch_test_macros.hpp>
import cleaner;

TEST_CASE("PESEL validation", "[validators]"){
    REQUIRE(is_valid_pesel("44051401359") == true);  // Poprawny PESEL
    REQUIRE(is_valid_pesel("44051401358") == false); // Zła cyfra kontrolna
    REQUIRE(is_valid_pesel("12345") == false); // Zła długość
}