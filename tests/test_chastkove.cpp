#include "MiniTest.h"
#include "../Pitannya.h"

TEST(chastkove_povnyi_zbih_daie_maks_bal) {
    ChastkovePitannya q("Q", 10.0, "енергетики");
    CHECK_NEAR(q.otsinyty("енергетики"), 10.0, 1e-9);
    CHECK_NEAR(q.otsinyty("ЕНЕРГЕТИКИ"), 10.0, 1e-9);    // регістр ігнорується
}

TEST(chastkove_bal_proportsiinyi_skhozhosti) {
    ChastkovePitannya q("Q", 10.0, "енергетики");        // 10 символів
    CHECK_NEAR(q.otsinyty("енергетик"), 9.0, 1e-9);      // 1 помилка -> схожість 0.9
    CHECK_NEAR(q.otsinyty("енергетек"), 8.0, 1e-9);      // 2 помилки -> 0.8
}

TEST(chastkove_nyzhche_porohu_daie_0) {
    ChastkovePitannya q("Q", 10.0, "енергетики");
    CHECK_NEAR(q.otsinyty("xyz"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty(""), 0.0, 1e-9);
}

TEST(chastkove_hranytsia_porohu_vkliuchno) {
    // "abcde" vs "abcxx": відстань 2 з 5 -> схожість рівно 0.6
    ChastkovePitannya zPorohom06("Q", 10.0, "abcde", 0.6);
    CHECK_NEAR(zPorohom06.otsinyty("abcxx"), 6.0, 1e-9);

    ChastkovePitannya zPorohom07("Q", 10.0, "abcde", 0.7);
    CHECK_NEAR(zPorohom07.otsinyty("abcxx"), 0.0, 1e-9);
}

TEST(chastkove_poroh_1_ie_tochnyi_zbih) {
    ChastkovePitannya q("Q", 10.0, "abcde", 1.0);
    CHECK_NEAR(q.otsinyty("abcde"), 10.0, 1e-9);
    CHECK_NEAR(q.otsinyty("abcd"), 0.0, 1e-9);
}

TEST(chastkove_chutlyve_do_rehistru) {
    ChastkovePitannya q("Q", 9.0, "Abc", 0.6, true);
    CHECK_NEAR(q.otsinyty("Abc"), 9.0, 1e-9);
    CHECK_NEAR(q.otsinyty("abc"), 6.0, 1e-9);            // 1 помилка з 3 -> 2/3 * 9
}

TEST(chastkove_bal_nikoly_ne_perevyshchuie_maksymum) {
    ChastkovePitannya q("Q", 10.0, "abc");
    CHECK_TRUE(q.otsinyty("abc") <= 10.0 + 1e-9);
    CHECK_TRUE(q.otsinyty("abcd") <= 10.0 + 1e-9);
    CHECK_TRUE(q.otsinyty("abcd") >= 0.0);
}

TEST(chastkove_konstruktor_perevirjaie_dani) {
    CHECK_THROWS(ChastkovePitannya("Q", 10.0, "abc", -0.1), std::invalid_argument);
    CHECK_THROWS(ChastkovePitannya("Q", 10.0, "abc", 1.1), std::invalid_argument);
    CHECK_THROWS(ChastkovePitannya("Q", 10.0, "  "), std::invalid_argument);
    CHECK_THROWS(ChastkovePitannya("Q", -5.0, "abc"), std::invalid_argument);
}
