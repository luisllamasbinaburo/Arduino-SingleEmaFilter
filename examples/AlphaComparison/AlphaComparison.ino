// Compare smoothing strengths in Serial Plotter at 115200 baud.
#include <SingleEMAFilterLib.h>

SingleEMAFilter<float> slowFilter(0.1);
SingleEMAFilter<float> fastFilter(0.6);
unsigned long sampleIndex = 0;

void setup() { Serial.begin(115200); }

void loop()
{
    const float raw = (sampleIndex++ % 80 < 40) ? 100.0f : 0.0f;
    Serial.print(raw);
    Serial.print('	');
    Serial.print(slowFilter.AddValue(raw));
    Serial.print('	');
    Serial.println(fastFilter.AddValue(raw));
    delay(50);
}
