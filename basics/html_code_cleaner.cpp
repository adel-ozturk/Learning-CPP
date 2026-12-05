#include <iostream>
#include <string>

std::string sCleanHtmlCode(std::string sCode) {
    const std::pair<std::string, std::string> replacements[] = {
        {"&lt;", "<"},
        {"&gt;", ">"},
        {"&amp;", "&"},
        {"&quot;", "\""},
        {"<br>", "\n"},
        {"\xC2\xA0", " "} // Non-breaking space (UTF-8 NBSP)
    };

    for (const auto& [sFrom, sTo] : replacements) {
        std::size_t pos = 0;
        while ((pos = sCode.find(sFrom, pos)) != std::string::npos) {
            sCode.replace(pos, sFrom.length(), sTo);
            pos += sTo.length();
        }
    }
    return sCode;
}

int main() {
    std::string sRawCode = R"(#include &lt;iostream&gt;<br>int main() {<br>    double dDollars = 1000.0;<br>    double dRate = 0.05;<br>    double dInterest = dDollars * dRate;<br>    std::cout &lt;&lt; &quot;Interest: $&quot; &lt;&lt; dInterest &lt;&lt; std::endl;<br>    return 0;<br>})";

    std::cout << "Original:\n" << sRawCode << "\n\n";
    std::string sCleaned = sCleanHtmlCode(sRawCode);
    std::cout << "Bereinigt:\n" << sCleaned << std::endl;

    return 0;
}
