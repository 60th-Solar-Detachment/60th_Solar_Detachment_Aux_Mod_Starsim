class CfgPatches {
    class solar_60th_uniform_Radios_TFAR {
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.02;
        requiredAddons[] = {"solar_60th_uniform_Radios", "tfar_core"};
        skipWhenMissingDependencies = 1;
    };
};

// One class per TFAR radio ID: solar_60th_Radio_CWP8_2 ... _1000, all inheriting from _1
#define RADIO(n) class solar_60th_Radio_CWP8_##n: solar_60th_Radio_CWP8_1 {};
#define RADIO_TENS(x) RADIO(x##0) RADIO(x##1) RADIO(x##2) RADIO(x##3) RADIO(x##4) RADIO(x##5) RADIO(x##6) RADIO(x##7) RADIO(x##8) RADIO(x##9)
#define RADIO_HUNDREDS(x) RADIO_TENS(x##0) RADIO_TENS(x##1) RADIO_TENS(x##2) RADIO_TENS(x##3) RADIO_TENS(x##4) RADIO_TENS(x##5) RADIO_TENS(x##6) RADIO_TENS(x##7) RADIO_TENS(x##8) RADIO_TENS(x##9)

class CfgWeapons {
    class solar_60th_Radio_CWP8;

    // _1 carries the TFAR instance settings; every other ID inherits from it
    class solar_60th_Radio_CWP8_1: solar_60th_Radio_CWP8 {
        scope = 1;
        scopeCurator = 1;
        scopeArsenal = 1;
        ace_arsenal_hide = 1;
        tf_prototype = 0;
        tf_radio = 1;
        ace_arsenal_uniqueBase = "solar_60th_Radio_CWP8";
    };

    // 2-9
    RADIO(2) RADIO(3) RADIO(4) RADIO(5) RADIO(6) RADIO(7) RADIO(8) RADIO(9)
    // 10-99
    RADIO_TENS(1) RADIO_TENS(2) RADIO_TENS(3) RADIO_TENS(4) RADIO_TENS(5) RADIO_TENS(6) RADIO_TENS(7) RADIO_TENS(8) RADIO_TENS(9)
    // 100-999
    RADIO_HUNDREDS(1) RADIO_HUNDREDS(2) RADIO_HUNDREDS(3) RADIO_HUNDREDS(4) RADIO_HUNDREDS(5) RADIO_HUNDREDS(6) RADIO_HUNDREDS(7) RADIO_HUNDREDS(8) RADIO_HUNDREDS(9)
    // 1000
    RADIO(1000)
};

#undef RADIO_HUNDREDS
#undef RADIO_TENS
#undef RADIO
