#include "MiniTest.h"
#include "../Pitannya.h"

TEST(tekstove_tochnyi_zbih_daie_maks_bal) {
    TekstovePitannya q("Q", 5.0, "Energetiki");
    CHECK_NEAR(q.otsinyty("Energetiki"), 5.0, 1e-9);
}

TEST(tekstove_nepravylna_vidpovid_daie_0) {
    TekstovePitannya q("Q", 5.0, "Energetiki");
    CHECK_NEAR(q.otsinyty("Kava"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("Energetik"), 0.0, 1e-9);   // "майже" - ще не збіг
}

TEST(tekstove_ihnoruie_rehistr_za_zamovchuvanniam) {
    TekstovePitannya q("Q", 5.0, "Energetiki");
    CHECK_NEAR(q.otsinyty("ENERGETIKI"), 5.0, 1e-9);
}

TEST(tekstove_chutlyve_do_rehistru) {
    TekstovePitannya q("Q", 5.0, "Energetiki", true);
    CHECK_NEAR(q.otsinyty("energetiki"), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("Energetiki"), 5.0, 1e-9);
}

TEST(tekstove_pratsiuie_z_kyrylytseiu) {
    TekstovePitannya q("Q", 4.0, "Енергетики");
    CHECK_NEAR(q.otsinyty("енергетики"), 4.0, 1e-9);
    CHECK_NEAR(q.otsinyty("ЕНЕРГЕТИКИ"), 4.0, 1e-9);
}

TEST(tekstove_ihnoruie_zaiyvi_probily) {
    TekstovePitannya q("Q", 5.0, "Lviv tower");
    CHECK_NEAR(q.otsinyty("   Lviv    tower  "), 5.0, 1e-9);
}

TEST(tekstove_porozhnia_vidpovid_daie_0) {
    TekstovePitannya q("Q", 5.0, "Energetiki");
    CHECK_NEAR(q.otsinyty(""), 0.0, 1e-9);
    CHECK_NEAR(q.otsinyty("   "), 0.0, 1e-9);
}

TEST(tekstove_heterery_ta_korektnist_konstruktora) {
    TekstovePitannya q("Tekst pytannia", 3.5, "a");
    CHECK_EQ(q.getTekst(), std::string("Tekst pytannia"));
    CHECK_NEAR(q.getMaxBaly(), 3.5, 1e-9);
    CHECK_TRUE(q.getOpcii().empty());
    CHECK_THROWS(TekstovePitannya("Q", -1.0, "a"), std::invalid_argument);
    CHECK_THROWS(TekstovePitannya("Q", 1.0, "   "), std::invalid_argument);
}
