// Open Serial Plotter at 115200 baud. No external hardware is required.
#include <SingleEMAFilterLib.h>

SingleEMAFilter<float> filter(0.25);
const float samples[] = { 0, 0, 10, 10, 10, 10, 4, 4, 4, 4 };

void setup()
{
    Serial.begin(115200);
    for (unsigned int i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        filter.AddValue(samples[i]);
        Serial.print(samples[i]);
        Serial.print('	');
        Serial.print(filter.GetLowPass());
        Serial.print('	');
        Serial.println(filter.GetHighPass());
        delay(100);
    }
}

void loop() {}
