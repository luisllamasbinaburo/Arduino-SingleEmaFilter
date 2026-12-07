#include <SingleEMAFilterLib.h>

SingleEMAFilter<float> filter(0.25);

void setup()
{
    Serial.begin(115200);
    Serial.println(filter.AddValue(100.0f)); // 25.00
    Serial.println(filter.GetHighPass());  // 75.00
    Serial.println(filter.AddValue(100.0f)); // 43.75
}

void loop() {}
