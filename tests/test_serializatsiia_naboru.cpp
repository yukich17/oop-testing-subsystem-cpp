#include "MiniTest.h"
#include "../NaborPytan.h"
#include <sstream>

static NaborPytan stvorytyNabir3() {
    std::vector<std::string> opts;
    opts.push_back("Tak");
    opts.push_back("Ni");
    opts.push_back("Mozhe");

    NaborPytan n;
    n.dodaty(std::make_shared<TekstovePitannya>("T-pytannia", 5.0, "vidpovid"));
    n.dodaty(std::make_shared<PitannyaIzVyborom>("V-pytannia", 10.0, opts, 1));
    n.dodaty(std::make_shared<ChastkovePitannya>("C-pytannia", 8.0, "etalon", 0.5));
    return n;
}

TEST(serializatsiia_naboru_zberizhaie_kilkist_pytan) {
    NaborPytan n = stvorytyNabir3();
    std::ostringstream os;
    n.zberehty(os);

    NaborPytan n2;
    std::istringstream is(os.str());
    int k = n2.zavantazhyty(is);
    CHECK_EQ(static_cast<size_t>(k), n.kilkist());
    CHECK_EQ(n2.kilkist(), n.kilkist());
}

TEST(serializatsiia_naboru_zberizhaie_maks_baly) {
    NaborPytan n = stvorytyNabir3();
    std::ostringstream os;
    n.zberehty(os);

    NaborPytan n2;
    std::istringstream is(os.str());
    n2.zavantazhyty(is);
    CHECK_NEAR(n2.maxBaly(), n.maxBaly(), 1e-9);
}

TEST(serializatsiia_naboru_polimorfizm_zberigaietsia) {
    NaborPytan n = stvorytyNabir3();
    std::vector<std::string> vidpovidi;
    vidpovidi.push_back("vidpovid");
    vidpovidi.push_back("2");
    vidpovidi.push_back("etalon");
    Rezultat r1 = n.otsinytyVsi(vidpovidi);

    std::ostringstream os;
    n.zberehty(os);

    NaborPytan n2;
    std::istringstream is(os.str());
    n2.zavantazhyty(is);
    Rezultat r2 = n2.otsinytyVsi(vidpovidi);

    CHECK_NEAR(r1.baly, r2.baly, 1e-9);
    CHECK_NEAR(r1.maxBaly, r2.maxBaly, 1e-9);
}

TEST(serializatsiia_porozhnioho_naboru_dae_0) {
    NaborPytan porozhnii;
    std::ostringstream os;
    porozhnii.zberehty(os);

    NaborPytan n2;
    std::istringstream is(os.str());
    int k = n2.zavantazhyty(is);
    CHECK_EQ(k, 0);
    CHECK_EQ(n2.kilkist(), static_cast<size_t>(0));
}

TEST(serializatsiia_kilka_naboriv_pidiaid) {
    // Серіалізуємо два набори в один буфер і зчитуємо їх послідовно
    NaborPytan n1;
    n1.dodaty(std::make_shared<TekstovePitannya>("Q1", 2.0, "a"));
    NaborPytan n2;
    n2.dodaty(std::make_shared<TekstovePitannya>("Q2", 3.0, "b"));
    n2.dodaty(std::make_shared<ChastkovePitannya>("Q3", 4.0, "ccc"));

    std::ostringstream os;
    n1.zberehty(os);
    n2.zberehty(os);

    NaborPytan zagalnyi;
    std::istringstream is(os.str());
    int k = zagalnyi.zavantazhyty(is);
    CHECK_EQ(k, 3);
    CHECK_NEAR(zagalnyi.maxBaly(), 9.0, 1e-9);
}

TEST(serializatsiia_z_optsiiamy_vyboru_zberigaietsia) {
    std::vector<std::string> opts;
    opts.push_back("Pershyi");
    opts.push_back("Druhyi");
    opts.push_back("Tretii");
    NaborPytan n;
    n.dodaty(std::make_shared<PitannyaIzVyborom>("V", 6.0, opts, 2));

    std::ostringstream os;
    n.zberehty(os);

    NaborPytan n2;
    std::istringstream is(os.str());
    n2.zavantazhyty(is);

    std::vector<std::string> o = n2.otrymaty(0)->getOpcii();
    CHECK_EQ(o.size(), static_cast<size_t>(3));
    CHECK_EQ(o[1], std::string("Druhyi"));
    CHECK_NEAR(n2.otrymaty(0)->otsinyty("3"), 6.0, 1e-9);
}
