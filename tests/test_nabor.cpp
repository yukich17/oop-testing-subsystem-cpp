#include "MiniTest.h"
#include "../NaborPytan.h"

static std::vector<std::string> dvaVarianty() {
    std::vector<std::string> v;
    v.push_back("Tak");
    v.push_back("Ni");
    return v;
}

// 3 питання: текстове (5), вибір (10), часткове (10) - разом 25
static NaborPytan stvorytyNabir() {
    NaborPytan n;
    n.dodaty(std::make_shared<TekstovePitannya>("T", 5.0, "Energetiki"));
    n.dodaty(std::make_shared<PitannyaIzVyborom>("V", 10.0, dvaVarianty(), 1));
    n.dodaty(std::make_shared<ChastkovePitannya>("C", 10.0, "abcdefghij"));
    return n;
}

TEST(nabor_porozhnii_dae_nuli) {
    NaborPytan n;
    Rezultat r = n.otsinytyVsi(std::vector<std::string>());
    CHECK_NEAR(r.baly, 0.0, 1e-9);
    CHECK_NEAR(r.maxBaly, 0.0, 1e-9);
    CHECK_NEAR(r.vidsotok(), 0.0, 1e-9);     // без ділення на нуль
}

TEST(nabor_maksymum_ie_sumoiu_maksymumiv_pytan) {
    NaborPytan n = stvorytyNabir();
    CHECK_NEAR(n.maxBaly(), 25.0, 1e-9);
    CHECK_EQ(n.kilkist(), static_cast<size_t>(3));
}

TEST(nabor_usi_pravylni_daiut_100_vidsotkiv) {
    NaborPytan n = stvorytyNabir();
    std::vector<std::string> a;
    a.push_back("energetiki");
    a.push_back("2");
    a.push_back("abcdefghij");
    Rezultat r = n.otsinytyVsi(a);
    CHECK_NEAR(r.baly, 25.0, 1e-9);
    CHECK_NEAR(r.vidsotok(), 100.0, 1e-9);
}

TEST(nabor_zmishani_vidpovidi_sumuiutsia) {
    NaborPytan n = stvorytyNabir();
    std::vector<std::string> a;
    a.push_back("energetiki");      // 5
    a.push_back("1");               // 0
    a.push_back("abcdefghxx");      // схожість 0.8 -> 8
    Rezultat r = n.otsinytyVsi(a);
    CHECK_NEAR(r.baly, 13.0, 1e-9);
    CHECK_NEAR(r.vidsotok(), 52.0, 1e-9);
}

TEST(nabor_menshe_vidpovidei_nizh_pytan_ne_ie_pomylkoiu) {
    NaborPytan n = stvorytyNabir();
    std::vector<std::string> a;
    a.push_back("energetiki");
    Rezultat r = n.otsinytyVsi(a);
    CHECK_NEAR(r.baly, 5.0, 1e-9);
    CHECK_NEAR(r.maxBaly, 25.0, 1e-9);
}

TEST(nabor_bilshe_vidpovidei_nizh_pytan_ie_pomylkoiu) {
    NaborPytan n = stvorytyNabir();
    std::vector<std::string> a(4, "x");
    CHECK_THROWS(n.otsinytyVsi(a), std::invalid_argument);
}

TEST(nabor_dodavannia_ta_vydalennia) {
    NaborPytan n = stvorytyNabir();
    CHECK_THROWS(n.dodaty(std::shared_ptr<Pitannya>()), std::invalid_argument);
    CHECK_TRUE(!n.vydalyty(10));
    CHECK_TRUE(n.vydalyty(0));
    CHECK_EQ(n.kilkist(), static_cast<size_t>(2));
    CHECK_NEAR(n.maxBaly(), 20.0, 1e-9);
    CHECK_THROWS(n.otrymaty(5), std::out_of_range);
}

TEST(nabor_ahrehatsiia_pytannia_zhyve_pislia_znyshchennia_naboru) {
    std::shared_ptr<Pitannya> q = std::make_shared<TekstovePitannya>("T", 5.0, "a");
    {
        NaborPytan pershyi;
        NaborPytan druhyi;
        pershyi.dodaty(q);
        druhyi.dodaty(q);                       // те саме питання у двох наборах
        CHECK_EQ(q.use_count(), 3);             // q + два набори
    }
    CHECK_EQ(q.use_count(), 1);                 // набори зникли, питання лишилось
    CHECK_NEAR(q->otsinyty("a"), 5.0, 1e-9);
}
