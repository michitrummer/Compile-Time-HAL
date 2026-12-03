// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <modm/platform/gpio/pins.hpp>

namespace bsl {
using namespace modm::platform;
using Input = Gpio::InputType;
using Output = Gpio::OutputType;
using Speed = Gpio::OutputSpeed;

enum class LedId { ld4, ex1, ex2, ex3, ex4, ex5, ex6, ex7, ex8 };
enum class SwitchId { b1, ex1, ex2, ex3, ex4, ex5, ex6, ex7, ex8 };

template<LedId> struct LedTraits;
template<SwitchId> struct SwitchTraits;

template<> struct LedTraits<LedId::ld4> { using Pin = GpioB13; };
template<> struct LedTraits<LedId::ex1> { using Pin = GpioB0; };
template<> struct LedTraits<LedId::ex2> { using Pin = GpioB1; };
template<> struct LedTraits<LedId::ex3> { using Pin = GpioB2; };
template<> struct LedTraits<LedId::ex4> { using Pin = GpioB3; };
template<> struct LedTraits<LedId::ex5> { using Pin = GpioB4; };
template<> struct LedTraits<LedId::ex6> { using Pin = GpioB5; };
template<> struct LedTraits<LedId::ex7> { using Pin = GpioE6; };
template<> struct LedTraits<LedId::ex8> { using Pin = GpioH0; };
template<> struct SwitchTraits<SwitchId::b1> { using Pin = GpioC13; };
template<> struct SwitchTraits<SwitchId::ex1> { using Pin = GpioA0; };
template<> struct SwitchTraits<SwitchId::ex2> { using Pin = GpioA1; };
template<> struct SwitchTraits<SwitchId::ex3> { using Pin = GpioA2; };
template<> struct SwitchTraits<SwitchId::ex4> { using Pin = GpioA3; };
template<> struct SwitchTraits<SwitchId::ex5> { using Pin = GpioC4; };
template<> struct SwitchTraits<SwitchId::ex6> { using Pin = GpioC5; };
template<> struct SwitchTraits<SwitchId::ex7> { using Pin = GpioD6; };
template<> struct SwitchTraits<SwitchId::ex8> { using Pin = GpioE7; };

template<LedId Id> struct Led {
  using Pin = typename LedTraits<Id>::Pin;
  void on() { Pin::set(); }
  void off() { Pin::reset(); }
};

template<SwitchId Id> struct Switch {
  using Pin = typename SwitchTraits<Id>::Pin;
  bool pressed() const { return Pin::read(); }
};

struct BoardConfig {
  // The common STM32Cube startup does not run modm hardware-init hooks.
  // Enable exactly the clocks used by the benchmark here, not all GPIOs.
  static void enableClocks(uint32_t mask) {
    RCC->AHB2ENR = RCC->AHB2ENR | mask;
    (void)RCC->AHB2ENR;
  }

  static void apply() {
    enableClocks(RCC_AHB2ENR_GPIOBEN | RCC_AHB2ENR_GPIOCEN);
    GpioC13::setInput(Input::Floating);
    GpioB13::configure(Input::Floating);
    GpioB13::setOutput(Output::PushPull, Speed::Low);
  }

  static void applyMultiEx() {
    enableClocks(RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN |
                 RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_GPIODEN |
                 RCC_AHB2ENR_GPIOEEN | RCC_AHB2ENR_GPIOHEN);

    // Use native modm aggregation for pins sharing a setting.
    GpioSet<GpioC13, GpioA2, GpioC5>::setInput(Input::Floating);
    GpioSet<GpioA0, GpioA3, GpioD6>::setInput(Input::PullUp);
    GpioSet<GpioA1, GpioC4, GpioE7>::setInput(Input::PullDown);

    GpioSet<GpioB13, GpioB2, GpioB5>::configure(Input::Floating);
    GpioSet<GpioB0, GpioB3, GpioE6>::configure(Input::PullUp);
    GpioSet<GpioB1, GpioB4, GpioH0>::configure(Input::PullDown);

    GpioB13::configure(Output::PushPull, Speed::Low);
    GpioSet<GpioB0, GpioB4>::configure(Output::PushPull, Speed::Medium);
    GpioSet<GpioB1, GpioB5>::configure(Output::OpenDrain, Speed::High);
    GpioSet<GpioB2, GpioE6>::configure(Output::PushPull, Speed::VeryHigh);
    GpioSet<GpioB3, GpioH0>::configure(Output::OpenDrain, Speed::Low);

    GpioSet<GpioB13, GpioB0, GpioB1, GpioB2, GpioB3, GpioB4,
            GpioB5, GpioE6, GpioH0>::setOutput();
  }
};
} // namespace bsl
