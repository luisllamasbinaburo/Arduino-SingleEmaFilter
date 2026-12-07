/***************************************************
Copyright (c) 2017 Luis Llamas
(www.luisllamas.es)

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. See the License for the specific language governing permissions and limitations under the License
 ****************************************************/

#ifndef SINGLE_EMA_FILTER_LIB_H
#define SINGLE_EMA_FILTER_LIB_H

// alpha must be between 0 and 1. Both outputs start at zero.
template <typename T>
class SingleEMAFilter
{
public:
    SingleEMAFilter(const double alpha)
        : _alpha(alpha), _lowPassFilter(T()), _highPassFilter(T()) {}

    T AddValue(const T value)
    {
        _lowPassFilter = static_cast<T>(_alpha * value + (1.0 - _alpha) * _lowPassFilter);
        _highPassFilter = static_cast<T>(value - _lowPassFilter);
        return GetLowPass();
    }

    T GetLowPass() { return _lowPassFilter; }
    T GetHighPass() { return _highPassFilter; }

private:
    double _alpha;
    T _lowPassFilter;
    T _highPassFilter;
};

#endif
