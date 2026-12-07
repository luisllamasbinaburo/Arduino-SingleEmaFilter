#include <SingleEMAFilterLib.h>
#include <fstream>
#include <iostream>
#include <cmath>
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: filter_visual output.svg\n"; return 1; }
    std::ofstream out(argv[1]);
    if (!out) return 1;
    out << "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 960 420' role='img' aria-labelledby='title desc'>"
        "<title id='title'>Single EMA filter response</title><desc id='desc'>A noisy step input with a low-pass output and high-pass residual, computed by SingleEMAFilter with alpha 0.15.</desc>"
        "<rect width='960' height='420' rx='20' fill='#102137'/>"
        "<g font-family='Arial,sans-serif' fill='#eef5ff'><text x='40' y='42' font-size='25' font-weight='bold'>Single EMA · smooth the signal</text>"
        "<text x='40' y='68' font-size='15'>Real library output · alpha = 0.15 · zero initial state</text>";
    for (int i=0;i<5;++i) {
        int y=107+i*54;
        out << "<path d='M65 " << y << " H920' stroke='#30455f'/><text x='22' y='" << y+5 << "' font-size='13'>" << 120-i*60 << "</text>";
    }
    SingleEMAFilter<double> filter(0.15);
    double raw[160], low[160], high[160];
    for (int i=0;i<160;++i) {
        raw[i]=(i>=25 && i<105 ? 100.0 : 0.0)+8*std::sin(i*1.9);
        low[i]=filter.AddValue(raw[i]);high[i]=filter.GetHighPass();
    }
    const char* colors[]={"#8495ad","#58d4c3","#ffbd69"};
    double* series[]={raw,low,high};
    for (int s=0;s<3;++s) {
        out << "<polyline fill='none' stroke='" << colors[s] << "' stroke-width='" << (s==0?1.5:2.5) << "' points='";
        for (int i=0;i<160;++i) out << 65+i*855.0/159 << ',' << 215-series[s][i]*0.9 << ' ';
        out << "'/>";
    }
    out << "<text x='65' y='370' font-size='14' fill='#8495ad'>Raw input</text><text x='260' y='370' font-size='14' fill='#58d4c3'>Low pass</text>"
        "<text x='450' y='370' font-size='14' fill='#ffbd69'>High pass = raw − low pass</text><text x='810' y='397' font-size='13'>Sample →</text></g></svg>";
}
