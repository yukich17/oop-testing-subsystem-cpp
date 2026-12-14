#include "MiniTest.h"
#include "../Pitannya.h"
#include <sstream>

static std::shared_ptr<Pitannya> perezavantazhyty(const Pitannya& q) {
    std::stringstream ss;
    q.zberehty(ss);
    return Pitannya::zavantazhyty(ss);
}

TEST(zberezhennia_tekstove_pytannia_kruhom) {
    TekstovePitannya q("Yake slovo?", 2.5, "Slovo", true);
    std::shared_ptr<Pitannya> r = perezavantazhyty(q);
    CHECK_TRUE(r != nullptr);
    CHECK_EQ(r->getTekst(), std::string("Yake slovo?"));
    CHECK_NEAR(r->getMaxBaly(), 2.5, 1e-9);
    CHECK_NEAR(r->otsinyty("Slovo"), 2.5, 1e-9);
    CHECK_NEAR(r->otsinyty("slovo"), 0.0, 1e-9);        // чутливість до регістру збереглась
}

TEST(zberezhennia_pytannia_z_vyborom_kruhom) {
    std::vector<Variant> v;
    v.push_back(Variant("Pershyi", true));
    v.push_back(Variant("Druhyi", false));
    v.push_back(Variant("Tretii", true));
    PitannyaIzVyborom q("Vyberit", 8.0, v);

    std::shared_ptr<Pitannya> r = perezavantazhyty(q);
    CHECK_TRUE(r != nullptr);
    CHECK_EQ(r->getOpcii().size(), static_cast<size_t>(3));
    CHECK_EQ(r->getOpcii()[1], std::string("Druhyi"));
    CHECK_NEAR(r->otsinyty("1,3"), 8.0, 1e-9);
    CHECK_NEAR(r->otsinyty("1"), 4.0, 1e-9);
}

TEST(zberezhennia_chastkove_pytannia_kruhom) {
    ChastkovePitannya q("Q", 10.0, "abcde", 0.6, false);
    std::shared_ptr<Pitannya> r = perezavantazhyty(q);
    CHECK_TRUE(r != nullptr);
    CHECK_NEAR(r->otsinyty("abcxx"), 6.0, 1e-9);        // поріг 0.6 збережено
}

TEST(zberezhennia_kyrylytsia_ne_psuietsia) {
    TekstovePitannya q("Столиця України?", 3.0, "Київ");
    std::shared_ptr<Pitannya> r = perezavantazhyty(q);
    CHECK_EQ(r->getTekst(), std::string("Столиця України?"));
    CHECK_NEAR(r->otsinyty("київ"), 3.0, 1e-9);
}

TEST(zberezhennia_kilkokh_pytan_pidriad_ta_kinets_danykh) {
    std::stringstream ss;
    TekstovePitannya(  "A", 1.0, "a").zberehty(ss);
    ChastkovePitannya( "B", 2.0, "bbb").zberehty(ss);
    TekstovePitannya(  "C", 3.0, "c").zberehty(ss);

    int kilkist = 0;
    while (std::shared_ptr<Pitannya> p = Pitannya::zavantazhyty(ss)) {
        ++kilkist;
    }
    CHECK_EQ(kilkist, 3);
}

TEST(zberezhennia_pereniesennia_riadka_u_teksti_ne_lamaie_format) {
    TekstovePitannya q("Riadok1\nRiadok2", 1.0, "a");
    std::shared_ptr<Pitannya> r = perezavantazhyty(q);
    CHECK_TRUE(r != nullptr);
    CHECK_EQ(r->getTekst(), std::string("Riadok1 Riadok2"));
}

TEST(zavantazhennia_nevidomyi_typ_abo_obirvani_dani) {
    std::stringstream nevidomyi("NEVIDOMYI\nx\n");
    CHECK_THROWS(Pitannya::zavantazhyty(nevidomyi), std::runtime_error);

    std::stringstream obirvani("TEKST\nQ\n5\n");
    CHECK_THROWS(Pitannya::zavantazhyty(obirvani), std::runtime_error);

    std::stringstream porozhnii("");
    CHECK_TRUE(Pitannya::zavantazhyty(porozhnii) == nullptr);
}
