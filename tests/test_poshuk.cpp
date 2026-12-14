#include "MiniTest.h"
#include "../NaborPytan.h"

// Допоміжна: набір з 4 різних питань (текстових та з вибором)
static NaborPytan stvorytyZmishanyi() {
    std::vector<std::string> opts2;
    opts2.push_back("Tak");
    opts2.push_back("Ni");

    NaborPytan n;
    n.dodaty(std::make_shared<TekstovePitannya>("T1", 5.0, "a"));
    n.dodaty(std::make_shared<PitannyaIzVyborom>("V1", 10.0, opts2, 0));
    n.dodaty(std::make_shared<ChastkovePitannya>("C1", 8.0, "abc"));
    n.dodaty(std::make_shared<TekstovePitannya>("T2", 3.0, "b"));
    return n;
}

TEST(poshuk_za_naiavnistiu_optsii_znaie_vybir) {
    NaborPytan n = stvorytyZmishanyi();
    std::vector<std::shared_ptr<Pitannya>> res = n.znayty(
        [](const std::shared_ptr<Pitannya>& p){ return !p->getOpcii().empty(); }
    );
    CHECK_EQ(res.size(), static_cast<size_t>(1));
    CHECK_EQ(res[0]->getTekst(), std::string("V1"));
}

TEST(poshuk_za_balamy_ne_menshe_8) {
    NaborPytan n = stvorytyZmishanyi();
    std::vector<std::shared_ptr<Pitannya>> res = n.znayty(
        [](const std::shared_ptr<Pitannya>& p){ return p->getMaxBaly() >= 8.0; }
    );
    CHECK_EQ(res.size(), static_cast<size_t>(2));   // 10 i 8
}

TEST(poshuk_shcho_ne_znaie_nichoho_dae_porozhnii_vektor) {
    NaborPytan n = stvorytyZmishanyi();
    std::vector<std::shared_ptr<Pitannya>> res = n.znayty(
        [](const std::shared_ptr<Pitannya>&){ return false; }
    );
    CHECK_TRUE(res.empty());
}

TEST(poshuk_shcho_znaie_vse_dae_usi_pytannia) {
    NaborPytan n = stvorytyZmishanyi();
    std::vector<std::shared_ptr<Pitannya>> res = n.znayty(
        [](const std::shared_ptr<Pitannya>&){ return true; }
    );
    CHECK_EQ(res.size(), n.kilkist());
}

TEST(poshuk_ne_zminuie_poriadok_v_nabori) {
    NaborPytan n = stvorytyZmishanyi();
    n.znayty([](const std::shared_ptr<Pitannya>&){ return true; });
    CHECK_EQ(n.otrymaty(0)->getTekst(), std::string("T1"));
    CHECK_EQ(n.otrymaty(3)->getTekst(), std::string("T2"));
}

TEST(poshuk_za_tekstom_maje_pidsriadok) {
    NaborPytan n = stvorytyZmishanyi();
    std::vector<std::shared_ptr<Pitannya>> res = n.znayty(
        [](const std::shared_ptr<Pitannya>& p){
            return p->getTekst().find("T") != std::string::npos;
        }
    );
    CHECK_EQ(res.size(), static_cast<size_t>(2));   // T1 i T2
}
