#include "MiniTest.h"
#include "../NaborPytan.h"

static NaborPytan stvorytyDlyaSortu() {
    std::vector<std::string> opts2;
    opts2.push_back("A");
    opts2.push_back("B");

    NaborPytan n;
    n.dodaty(std::make_shared<TekstovePitannya>("LongerText", 3.0, "a"));
    n.dodaty(std::make_shared<PitannyaIzVyborom>("Q2", 10.0, opts2, 0));
    n.dodaty(std::make_shared<ChastkovePitannya>("Q3", 7.0, "abc"));
    n.dodaty(std::make_shared<TekstovePitannya>("Q1", 1.0, "b"));
    return n;
}

TEST(sortuvannia_za_zrostanniam_baliv) {
    NaborPytan n = stvorytyDlyaSortu();
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>& a, const std::shared_ptr<Pitannya>& b){
            return a->getMaxBaly() < b->getMaxBaly();
        }
    );
    CHECK_NEAR(n.otrymaty(0)->getMaxBaly(), 1.0, 1e-9);
    CHECK_NEAR(n.otrymaty(1)->getMaxBaly(), 3.0, 1e-9);
    CHECK_NEAR(n.otrymaty(2)->getMaxBaly(), 7.0, 1e-9);
    CHECK_NEAR(n.otrymaty(3)->getMaxBaly(), 10.0, 1e-9);
}

TEST(sortuvannia_za_spadanniam_baliv) {
    NaborPytan n = stvorytyDlyaSortu();
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>& a, const std::shared_ptr<Pitannya>& b){
            return a->getMaxBaly() > b->getMaxBaly();
        }
    );
    CHECK_NEAR(n.otrymaty(0)->getMaxBaly(), 10.0, 1e-9);
    CHECK_NEAR(n.otrymaty(3)->getMaxBaly(), 1.0, 1e-9);
}

TEST(sortuvannia_za_dovzhinoiu_tekstu) {
    NaborPytan n = stvorytyDlyaSortu();
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>& a, const std::shared_ptr<Pitannya>& b){
            return a->getTekst().size() < b->getTekst().size();
        }
    );
    // "Q1", "Q2", "Q3" (len 2) йдуть перед "LongerText" (len 10)
    CHECK_EQ(n.otrymaty(3)->getTekst(), std::string("LongerText"));
}

TEST(sortuvannia_ne_vtrachaie_pytannia) {
    NaborPytan n = stvorytyDlyaSortu();
    size_t do_sortu = n.kilkist();
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>& a, const std::shared_ptr<Pitannya>& b){
            return a->getMaxBaly() < b->getMaxBaly();
        }
    );
    CHECK_EQ(n.kilkist(), do_sortu);
}

TEST(sortuvannia_zberihaie_maks_baly) {
    NaborPytan n = stvorytyDlyaSortu();
    double totalDo = n.maxBaly();
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>& a, const std::shared_ptr<Pitannya>& b){
            return a->getMaxBaly() > b->getMaxBaly();
        }
    );
    CHECK_NEAR(n.maxBaly(), totalDo, 1e-9);
}

TEST(sortuvannia_porozhnioho_naboru_ne_vykyduie_vynatok) {
    NaborPytan n;
    n.vidsortuvatyZa(
        [](const std::shared_ptr<Pitannya>&, const std::shared_ptr<Pitannya>&){
            return false;
        }
    );
    CHECK_EQ(n.kilkist(), static_cast<size_t>(0));
}
