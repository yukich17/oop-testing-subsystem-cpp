#include "Pitannya.h"
#include "TekstUtils.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

namespace {

const char* TAG_TEKST = "TEKST";
const char* TAG_VYBIR = "VYBIR";
const char* TAG_CHASTKOVE = "CHASTKOVE";

// У файлі кожне поле займає один рядок, тому переноси рядків у тексті прибираємо
string odnorydkovyy(string s) {
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\n' || s[i] == '\r') s[i] = ' ';
    }
    return s;
}

string chytatyRiadok(istream& is, const char* pole) {
    string r;
    if (!getline(is, r)) {
        throw runtime_error(string("Pytannya: obirvani dani, nemaie polia '") + pole + "'");
    }
    if (!r.empty() && r[r.size() - 1] == '\r') r.erase(r.size() - 1);
    return r;
}

double chytatyDouble(istream& is, const char* pole) {
    string r = chytatyRiadok(is, pole);
    try {
        size_t pos = 0;
        double v = stod(r, &pos);
        if (pos != r.size()) throw invalid_argument("zayvi symvoly");
        return v;
    } catch (const exception&) {
        throw runtime_error(string("Pytannya: nekorektne chyslo u poli '") + pole + "'");
    }
}

void zapysatyDouble(ostream& os, double v) {
    streamsize staryi = os.precision(12);
    os << v << "\n";
    os.precision(staryi);
}

// Розбирає "1,3" / "1 3" / " 2 " на номери. false, якщо є сторонні символи або порожньо.
bool rozibratyNomery(const string& s, vector<int>& out) {
    out.clear();
    string potochne;
    for (size_t i = 0; i <= s.size(); ++i) {
        char c = (i < s.size()) ? s[i] : ' ';
        if (c >= '0' && c <= '9') {
            potochne += c;
            if (potochne.size() > 6) return false;
        } else if (c == ' ' || c == ',' || c == ';' || c == '\t') {
            if (!potochne.empty()) {
                out.push_back(stoi(potochne));
                potochne.clear();
            }
        } else {
            return false;
        }
    }
    return !out.empty();
}

} // namespace

// ================= Variant =================
Variant::Variant(const string& t, bool isPravylnyy) : tekst(t), pravylnyy(isPravylnyy) {}

string Variant::getTekst() const { return tekst; }
bool Variant::isPravylnyy() const { return pravylnyy; }

// ================= Pitannya =================
Pitannya::Pitannya(const string& tekstPytannya, double baly)
    : tekst(tekstPytannya), maxBaly(baly) {
    if (baly < 0.0) {
        throw invalid_argument("Pitannya: maxBaly ne mozhe buty vidiemnym");
    }
}

string Pitannya::getTekst() const { return tekst; }
double Pitannya::getMaxBaly() const { return maxBaly; }

vector<string> Pitannya::getOpcii() const {
    return vector<string>();    // для питань без вибору варіантів немає
}

shared_ptr<Pitannya> Pitannya::zavantazhyty(istream& is) {
    string tag;
    if (!getline(is, tag)) return nullptr;   // кінець даних
    if (!tag.empty() && tag[tag.size() - 1] == '\r') tag.erase(tag.size() - 1);

    if (tag == TAG_TEKST) {
        string q = chytatyRiadok(is, "tekst");
        double baly = chytatyDouble(is, "baly");
        string prav = chytatyRiadok(is, "vidpovid");
        string reg = chytatyRiadok(is, "rehistr");
        return make_shared<TekstovePitannya>(q, baly, prav, reg == "1");
    }
    if (tag == TAG_VYBIR) {
        string q = chytatyRiadok(is, "tekst");
        double baly = chytatyDouble(is, "baly");
        int n = static_cast<int>(chytatyDouble(is, "kilkist"));
        vector<Variant> v;
        for (int i = 0; i < n; ++i) {
            string flag = chytatyRiadok(is, "pravylnyy");
            string t = chytatyRiadok(is, "variant");
            v.push_back(Variant(t, flag == "1"));
        }
        return make_shared<PitannyaIzVyborom>(q, baly, v);
    }
    if (tag == TAG_CHASTKOVE) {
        string q = chytatyRiadok(is, "tekst");
        double baly = chytatyDouble(is, "baly");
        string prav = chytatyRiadok(is, "vidpovid");
        double porih = chytatyDouble(is, "porih");
        string reg = chytatyRiadok(is, "rehistr");
        return make_shared<ChastkovePitannya>(q, baly, prav, porih, reg == "1");
    }
    throw runtime_error("Pitannya: nevidomyi typ pytannia '" + tag + "'");
}

// ================= TekstovePitannya =================
TekstovePitannya::TekstovePitannya(const string& qText, double baly, const string& correct, bool sensitive)
    : Pitannya(qText, baly), pravylnaVidpovid(correct), chutlyviDoRegistru(sensitive) {
    if (tekstutils::normalizuvaty(correct, false).empty()) {
        throw invalid_argument("TekstovePitannya: pravylna vidpovid ne mozhe buty porozhnoiu");
    }
}

double TekstovePitannya::otsinyty(const string& vidpovidKorystuvacha) const {
    bool ihnorRehistr = !chutlyviDoRegistru;
    u32string vidp = tekstutils::normalizuvaty(vidpovidKorystuvacha, ihnorRehistr);
    u32string prav = tekstutils::normalizuvaty(pravylnaVidpovid, ihnorRehistr);
    return (vidp == prav) ? maxBaly : 0.0;
}

void TekstovePitannya::zberehty(ostream& os) const {
    os << TAG_TEKST << "\n" << odnorydkovyy(tekst) << "\n";
    zapysatyDouble(os, maxBaly);
    os << odnorydkovyy(pravylnaVidpovid) << "\n" << (chutlyviDoRegistru ? 1 : 0) << "\n";
}

// ================= PitannyaIzVyborom =================
vector<Variant> PitannyaIzVyborom::pobuduvatyVarianty(const vector<string>& opts, int correctIdx) {
    if (correctIdx < 0 || static_cast<size_t>(correctIdx) >= opts.size()) {
        throw invalid_argument("PitannyaIzVyborom: indeks pravylnoi vidpovidi poza mezhamy");
    }
    vector<Variant> res;
    for (size_t i = 0; i < opts.size(); ++i) {
        res.push_back(Variant(opts[i], static_cast<int>(i) == correctIdx));
    }
    return res;
}

PitannyaIzVyborom::PitannyaIzVyborom(const string& qText, double baly, const vector<Variant>& variants)
    : Pitannya(qText, baly), varianty(variants) {
    if (varianty.size() < 2) {
        throw invalid_argument("PitannyaIzVyborom: potribno shchonaimenshe 2 varianty");
    }
    bool ieChyPravylna = false;
    for (size_t i = 0; i < varianty.size(); ++i) {
        if (varianty[i].isPravylnyy()) ieChyPravylna = true;
    }
    if (!ieChyPravylna) {
        throw invalid_argument("PitannyaIzVyborom: potribna shchonaimenshe odna pravylna vidpovid");
    }
}

PitannyaIzVyborom::PitannyaIzVyborom(const string& qText, double baly, const vector<string>& opts, int correctIdx)
    : PitannyaIzVyborom(qText, baly, pobuduvatyVarianty(opts, correctIdx)) {}

double PitannyaIzVyborom::otsinyty(const string& vidpovidKorystuvacha) const {
    vector<int> obrani;
    if (!rozibratyNomery(vidpovidKorystuvacha, obrani)) return 0.0;

    sort(obrani.begin(), obrani.end());
    obrani.erase(unique(obrani.begin(), obrani.end()), obrani.end());

    int virno = 0, khybno = 0, vsioPravylnykh = 0;
    for (size_t i = 0; i < varianty.size(); ++i) {
        if (varianty[i].isPravylnyy()) ++vsioPravylnykh;
    }

    for (size_t i = 0; i < obrani.size(); ++i) {
        int n = obrani[i];
        if (n < 1 || static_cast<size_t>(n) > varianty.size()) return 0.0;  // неіснуючий номер
        if (varianty[n - 1].isPravylnyy()) ++virno; else ++khybno;
    }

    double chastka = static_cast<double>(virno - khybno) / vsioPravylnykh;
    if (chastka < 0.0) chastka = 0.0;
    return maxBaly * chastka;
}

vector<string> PitannyaIzVyborom::getOpcii() const {
    vector<string> res;
    for (size_t i = 0; i < varianty.size(); ++i) res.push_back(varianty[i].getTekst());
    return res;
}

void PitannyaIzVyborom::zberehty(ostream& os) const {
    os << TAG_VYBIR << "\n" << odnorydkovyy(tekst) << "\n";
    zapysatyDouble(os, maxBaly);
    os << varianty.size() << "\n";
    for (size_t i = 0; i < varianty.size(); ++i) {
        os << (varianty[i].isPravylnyy() ? 1 : 0) << "\n" << odnorydkovyy(varianty[i].getTekst()) << "\n";
    }
}

// ================= ChastkovePitannya =================
ChastkovePitannya::ChastkovePitannya(const string& qText, double baly, const string& correct,
                                     double porihSchozhosti, bool sensitive)
    : Pitannya(qText, baly), pravylnaVidpovid(correct), porih(porihSchozhosti), chutlyviDoRegistru(sensitive) {
    if (porih < 0.0 || porih > 1.0) {
        throw invalid_argument("ChastkovePitannya: porih maie buty u mezhakh [0; 1]");
    }
    if (tekstutils::normalizuvaty(correct, false).empty()) {
        throw invalid_argument("ChastkovePitannya: pravylna vidpovid ne mozhe buty porozhnoiu");
    }
}

double ChastkovePitannya::getPorih() const { return porih; }

double ChastkovePitannya::otsinyty(const string& vidpovidKorystuvacha) const {
    bool ihnorRehistr = !chutlyviDoRegistru;
    u32string vidp = tekstutils::normalizuvaty(vidpovidKorystuvacha, ihnorRehistr);
    u32string prav = tekstutils::normalizuvaty(pravylnaVidpovid, ihnorRehistr);

    double schozhist = tekstutils::podibnist(vidp, prav);
    if (schozhist + 1e-9 < porih) return 0.0;      // 1e-9 - захист від похибки double
    if (schozhist > 1.0) schozhist = 1.0;
    return maxBaly * schozhist;
}

void ChastkovePitannya::zberehty(ostream& os) const {
    os << TAG_CHASTKOVE << "\n" << odnorydkovyy(tekst) << "\n";
    zapysatyDouble(os, maxBaly);
    os << odnorydkovyy(pravylnaVidpovid) << "\n";
    zapysatyDouble(os, porih);
    os << (chutlyviDoRegistru ? 1 : 0) << "\n";
}
