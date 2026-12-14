#include "MiniTest.h"
#include "../TekstUtils.h"

using namespace tekstutils;

TEST(normalizatsiia_prybyraie_zaiyvi_probily) {
    CHECK_TRUE(normalizuvaty("  Hello   World \t", true) == U"hello world");
    CHECK_TRUE(normalizuvaty("   ", true).empty());
}

TEST(normalizatsiia_zberihaie_rehistr_koly_treba) {
    CHECK_TRUE(normalizuvaty("AbC", false) == U"AbC");
    CHECK_TRUE(normalizuvaty("AbC", true) == U"abc");
}

TEST(nyzhnii_rehistr_dlia_kyrylytsi) {
    CHECK_TRUE(normalizuvaty("ЕНЕРГЕТИКИ", true) == normalizuvaty("енергетики", true));
    CHECK_TRUE(normalizuvaty("Ґанок Єнот Їжак Іра", true) == normalizuvaty("ґанок єнот їжак іра", true));
}

TEST(vidstan_levenshteina_bazovi_vypadky) {
    CHECK_EQ(vidstanLevenshteina(U"kitten", U"sitting"), static_cast<size_t>(3));
    CHECK_EQ(vidstanLevenshteina(U"", U"abc"), static_cast<size_t>(3));
    CHECK_EQ(vidstanLevenshteina(U"abc", U"abc"), static_cast<size_t>(0));
}

TEST(podibnist_v_mezhakh_0_1) {
    CHECK_NEAR(podibnist(U"", U""), 1.0, 1e-9);
    CHECK_NEAR(podibnist(U"abc", U"abc"), 1.0, 1e-9);
    CHECK_NEAR(podibnist(U"abcd", U"abce"), 0.75, 1e-9);
    CHECK_NEAR(podibnist(U"abc", U"xyz"), 0.0, 1e-9);
}

TEST(nekorektnyi_utf8_ne_lamaie_robotu) {
    std::u32string r = dekoduvatyUtf8(std::string("\xFF\xFE"));
    CHECK_EQ(r.size(), static_cast<size_t>(2));
}
