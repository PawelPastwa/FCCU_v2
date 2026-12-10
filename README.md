# FCCU v2 (Fuel Cell Control Unit) — Kompletna Księga Techniczna i Dokumentacja Projektu


| Parametr | Opis |
| --- | --- |
| **Projekt i rola** | FCCU v2 (Fuel Cell Control Unit) — dedykowany sterownik ogniwa paliwowego w pojeździe wodorowym |
| **Sprzęt docelowy** | ESP32-S3 na autorskiej płytce `fccu_v2` (CAN 500 kbps, PWM 25 kHz, ADC, ADS1015, BME280, NVS Flash) |
| **System operacyjny** | Zephyr RTOS (wątki czasu rzeczywistego, kolejka zdarzeń + flagi atomowe, watchdog, testy ztest) |
| **Zakres księgi** | 100% projektu: wszystkie 49 plików kodu i konfiguracji (6 095 linii) wraz z pełnymi blokami kodu |
| **Dla kogo napisano** | Dla każdego — od osoby bez żadnego doświadczenia w programowaniu po przyszłego opiekuna projektu |
| **Jakość i testy** | Kompilacja `-Wall -Wextra -Werror`, 8 zestawów testów jednostkowych i integracyjnych (62 testy, 100% PASS) |
| **Komunikacja CAN** | 29-bit Extended IDs, 500 kbps, pełna zgodność z biblioteką `lib-can-definitions` (DBC) |

> [!TIP]
> **Jak czytać tę dokumentację?** Jeśli dopiero zaczynasz i nigdy wcześniej nie programowałeś, przeczytaj najpierw **Część I (Elementarz od zera)** oraz **Część II (Architektura — dlaczego tak?)**. Każde trudniejsze słowo jest tłumaczone na prostych przykładach z codziennego życia. Jeśli szukasz konkretnego pliku lub chcesz zmienić coś w kodzie — użyj klikalnego Spisu treści poniżej albo przejdź do **Części X**.

---

## Spis treści

- [Część I. Elementarz od zera: Czego potrzebujesz, zanim przeczytasz pierwszą linijkę kodu](#część-i-elementarz-od-zera-czego-potrzebujesz-zanim-przeczytasz-pierwszą-linijkę-kodu)
- [Część II. Architektura projektu i decyzje projektowe („Dlaczego tak, a nie inaczej?”)](#część-ii-architektura-projektu-i-decyzje-projektowe-dlaczego-tak-a-nie-inaczej)
- [Część III. Budowanie programu i mapa płytki fccu_v2 (10 plików — linijka po linijce)](#część-iii-budowanie-programu-i-mapa-płytki-fccu_v2-10-plików--linijka-po-linijce)
- [Część IV. Konfiguracja, zdarzenia i start programu (3 pliki — linijka po linijce)](#część-iv-konfiguracja-zdarzenia-i-start-programu-3-pliki--linijka-po-linijce)
- [Część V. Mózg sterownika — warstwa czystej logiki src/core/ (11 plików — linijka po linijce)](#część-v-mózg-sterownika--warstwa-czystej-logiki-srccore-11-plików--linijka-po-linijce)
- [Część VI. Ręce i zmysły sterownika — warstwa sprzętowa src/bsp/ (12 plików — linijka po linijce)](#część-vi-ręce-i-zmysły-sterownika--warstwa-sprzętowa-srcbsp-12-plików--linijka-po-linijce)
- [Część VII. Tłumacz sieci pojazdu — warstwa komunikacji src/comm/ (2 pliki — linijka po linijce)](#część-vii-tłumacz-sieci-pojazdu--warstwa-komunikacji-srccomm-2-pliki--linijka-po-linijce)
- [Część VIII. Zestaw 62 testów automatycznych — folder tests/ (10 plików — linijka po linijce)](#część-viii-zestaw-62-testów-automatycznych--folder-tests-10-plików--linijka-po-linijce)
- [Część IX. Stanowiskowy tester CAN na komputer PC — fccu_tester.py (903 linie — blok po bloku)](#część-ix-stanowiskowy-tester-can-na-komputer-pc--fccu_testerpy-903-linie--blok-po-bloku)
- [Część X. Instrukcja obsługi, mapa CAN, komendy i poradnik edycji kodu](#część-x-instrukcja-obsługi-mapa-can-komendy-i-poradnik-edycji-kodu)
- [Część XI. Wielki słowniczek pojęć (A–Z) — bez technicznego żargonu](#część-xi-wielki-słowniczek-pojęć-az--bez-technicznego-żargonu)

<details>
<summary><strong>Szybki indeks wszystkich 49 opisanych plików projektu (kliknij, aby rozwinąć)</strong></summary>

- [Plik `CMakeLists.txt` — Przepis na zbudowanie głównego programu (35 linii)](#plik-cmakeliststxt--przepis-na-zbudowanie-głównego-programu-35-linii)
- [Plik `prj.conf` — Tablica przełączników funkcji Zephyra (Kconfig) (35 linii)](#plik-prjconf--tablica-przełączników-funkcji-zephyra-kconfig-35-linii)
- [Plik `boards/espressif/fccu_v2/board.yml` — Dowód osobisty płytki fccu_v2 dla Zephyra 4.x (6 linii)](#plik-boardsespressiffccu_v2boardyml--dowód-osobisty-płytki-fccu_v2-dla-zephyra-4x-6-linii)
- [Plik `boards/espressif/fccu_v2/fccu_v2.yaml` — Metadane architektury dla narzędzia Twister i IDE (7 linii)](#plik-boardsespressiffccu_v2fccu_v2yaml--metadane-architektury-dla-narzędzia-twister-i-ide-7-linii)
- [Plik `boards/espressif/fccu_v2/Kconfig` — Wymóg minimalnej sterty zgłaszany przez płytkę (3 linii)](#plik-boardsespressiffccu_v2kconfig--wymóg-minimalnej-sterty-zgłaszany-przez-płytkę-3-linii)
- [Plik `boards/espressif/fccu_v2/Kconfig.fccu_v2` — Łącznik płytki z układem SOC_ESP32S3 (3 linii)](#plik-boardsespressiffccu_v2kconfigfccu_v2--łącznik-płytki-z-układem-soc_esp32s3-3-linii)
- [Plik `boards/espressif/fccu_v2/fccu_v2_procpu_defconfig` — Bazowe opcje Kconfig każdej aplikacji na fccu_v2 (9 linii)](#plik-boardsespressiffccu_v2fccu_v2_procpu_defconfig--bazowe-opcje-kconfig-każdej-aplikacji-na-fccu_v2-9-linii)
- [Plik `boards/espressif/fccu_v2/board.cmake` — Konfiguracja wgrywania (west flash) i debuggera OpenOCD (16 linii)](#plik-boardsespressiffccu_v2boardcmake--konfiguracja-wgrywania-west-flash-i-debuggera-openocd-16-linii)
- [Plik `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` — Mapa przypisania funkcji wewnętrznych do fizycznych nóżek GPIO (Pinmux) (133 linii)](#plik-boardsespressiffccu_v2fccu_v2-pinctrldtsi--mapa-przypisania-funkcji-wewnętrznych-do-fizycznych-nóżek-gpio-pinmux-133-linii)
- [Plik `boards/espressif/fccu_v2/fccu_v2_procpu.dts` — Główna mapa urządzeń całej płytki FCCU v2 (Devicetree) (325 linii)](#plik-boardsespressiffccu_v2fccu_v2_procpudts--główna-mapa-urządzeń-całej-płytki-fccu-v2-devicetree-325-linii)
- [Plik `src/fccu_config.h` — Centralna tablica wszystkich stałych, progów i przełączników (87 linii)](#plik-srcfccu_configh--centralna-tablica-wszystkich-stałych-progów-i-przełączników-87-linii)
- [Plik `src/fccu_events.h` — Słownik 9 zdarzeń, kolejka fccu_event_q i atomowa siatka bezpieczeństwa (71 linii)](#plik-srcfccu_eventsh--słownik-9-zdarzeń-kolejka-fccu_event_q-i-atomowa-siatka-bezpieczeństwa-71-linii)
- [Plik `src/main.c` — Punkt startowy programu, definicja kolejki, wątek 100 Hz i spięcie ze sprzętem (113 linii)](#plik-srcmainc--punkt-startowy-programu-definicja-kolejki-wątek-100-hz-i-spięcie-ze-sprzętem-113-linii)
- [Plik `src/core/fccu_state.h` — Menu maszyny stanów pracy sterownika (25 linii)](#plik-srccorefccu_stateh--menu-maszyny-stanów-pracy-sterownika-25-linii)
- [Plik `src/core/fccu_state.c` — Implementacja maszyny stanów i failsafe 3000 ms (62 linii)](#plik-srccorefccu_statec--implementacja-maszyny-stanów-i-failsafe-3000-ms-62-linii)
- [Plik `src/core/fccu_valves.h` — Menu logiki zaworu głównego i zaworu przedmuchowego (Purge) (47 linii)](#plik-srccorefccu_valvesh--menu-logiki-zaworu-głównego-i-zaworu-przedmuchowego-purge-47-linii)
- [Plik `src/core/fccu_valves.c` — Logika bezpieczeństwa zaworów, Anti-Idiot i auto-purge (126 linii)](#plik-srccorefccu_valvesc--logika-bezpieczeństwa-zaworów-anti-idiot-i-auto-purge-126-linii)
- [Plik `src/core/fccu_fan.h` — Menu logiki chłodzenia (MANUAL, histereza, PID) (35 linii)](#plik-srccorefccu_fanh--menu-logiki-chłodzenia-manual-histereza-pid-35-linii)
- [Plik `src/core/fccu_fan.c` — Algorytmy wentylatora: MANUAL, histereza, PID z anti-windup i fail-safe NTC (136 linii)](#plik-srccorefccu_fanc--algorytmy-wentylatora-manual-histereza-pid-z-anti-windup-i-fail-safe-ntc-136-linii)
- [Plik `src/core/fccu_flow.h` — Menu kalkulatora przepływu i zużycia wodoru (26 linii)](#plik-srccorefccu_flowh--menu-kalkulatora-przepływu-i-zużycia-wodoru-26-linii)
- [Plik `src/core/fccu_flow.c` — Obliczenia przepływu i objętości H2 na arytmetyce 64-bitowej (66 linii)](#plik-srccorefccu_flowc--obliczenia-przepływu-i-objętości-h2-na-arytmetyce-64-bitowej-66-linii)
- [Plik `src/core/fccu_scaling.h` — Przeliczniki mV ADC na bary, wolty, ampery i temperaturę NTC (100 linii)](#plik-srccorefccu_scalingh--przeliczniki-mv-adc-na-bary-wolty-ampery-i-temperaturę-ntc-100-linii)
- [Plik `src/core/fccu_controller.h` — Menu głównego kontrolera FCCU i tabela wtyczek sprzętowych HAL (62 linii)](#plik-srccorefccu_controllerh--menu-głównego-kontrolera-fccu-i-tabela-wtyczek-sprzętowych-hal-62-linii)
- [Plik `src/core/fccu_controller.c` — Główny koordynator całej logiki FCCU — zdarzenia, flagi krytyczne, failsafe i pętla (438 linii)](#plik-srccorefccu_controllerc--główny-koordynator-całej-logiki-fccu--zdarzenia-flagi-krytyczne-failsafe-i-pętla-438-linii)
- [Plik `src/bsp/fccu_actuators.h` — Menu elementów wykonawczych (zawory i PWM wentylatora) (18 linii)](#plik-srcbspfccu_actuatorsh--menu-elementów-wykonawczych-zawory-i-pwm-wentylatora-18-linii)
- [Plik `src/bsp/fccu_actuators.c` — Sterowanie fizycznymi zaworami, PWM 25 kHz i nieblokującym timerem purge (68 linii)](#plik-srcbspfccu_actuatorsc--sterowanie-fizycznymi-zaworami-pwm-25-khz-i-nieblokującym-timerem-purge-68-linii)
- [Plik `src/bsp/fccu_button.h` — Menu obsługi przycisku na płytce (10 linii)](#plik-srcbspfccu_buttonh--menu-obsługi-przycisku-na-płytce-10-linii)
- [Plik `src/bsp/fccu_button.c` — Eliminacja drgań styków (debounce) oraz wykrywanie 1x i 2x kliknięcia (77 linii)](#plik-srcbspfccu_buttonc--eliminacja-drgań-styków-debounce-oraz-wykrywanie-1x-i-2x-kliknięcia-77-linii)
- [Plik `src/bsp/fccu_sensors.h` — Menu wszystkich czujników (NTC, ADC/ADS1015, BME280, przepływomierz H2) (39 linii)](#plik-srcbspfccu_sensorsh--menu-wszystkich-czujników-ntc-adcads1015-bme280-przepływomierz-h2-39-linii)
- [Plik `src/bsp/fccu_sensors.c` — Obsługa przerwania przepływomierza, ADC, ADS1015, termistora NTC i BME280 (285 linii)](#plik-srcbspfccu_sensorsc--obsługa-przerwania-przepływomierza-adc-ads1015-termistora-ntc-i-bme280-285-linii)
- [Plik `src/bsp/fccu_storage.h` — Menu pamięci nieulotnej Flash (NVS) (33 linii)](#plik-srcbspfccu_storageh--menu-pamięci-nieulotnej-flash-nvs-33-linii)
- [Plik `src/bsp/fccu_storage.c` — Trwały zapis i odczyt konfiguracji w systemie plików NVS (Flash) (114 linii)](#plik-srcbspfccu_storagec--trwały-zapis-i-odczyt-konfiguracji-w-systemie-plików-nvs-flash-114-linii)
- [Plik `src/bsp/fccu_watchdog.h` — Menu sprzętowego watchdoga (strażnika zawieszenia) (7 linii)](#plik-srcbspfccu_watchdogh--menu-sprzętowego-watchdoga-strażnika-zawieszenia-7-linii)
- [Plik `src/bsp/fccu_watchdog.c` — Konfiguracja i obsługa sprzętowego watchdoga ESP32-S3 (2000 ms) (46 linii)](#plik-srcbspfccu_watchdogc--konfiguracja-i-obsługa-sprzętowego-watchdoga-esp32-s3-2000-ms-46-linii)
- [Plik `src/bsp/system_status.h` — Menu sygnalizacji stanu diodą LED (19 linii)](#plik-srcbspsystem_statush--menu-sygnalizacji-stanu-diodą-led-19-linii)
- [Plik `src/bsp/system_status.c` — Dedykowany wątek mrugania diodą statusu CAN z natychmiastowym wybudzaniem (86 linii)](#plik-srcbspsystem_statusc--dedykowany-wątek-mrugania-diodą-statusu-can-z-natychmiastowym-wybudzaniem-86-linii)
- [Plik `src/comm/fccu_can.h` — Menu warstwy CAN i struktura paczki telemetrycznej fccu_telemetry_t (37 linii)](#plik-srccommfccu_canh--menu-warstwy-can-i-struktura-paczki-telemetrycznej-fccu_telemetry_t-37-linii)
- [Plik `src/comm/fccu_can.c` — Pełna obsługa magistrali CAN: filtry 29-bit, odbiór RX, wysyłka TX, BUS_OFF i napięcie MCU 0x104 (388 linii)](#plik-srccommfccu_canc--pełna-obsługa-magistrali-can-filtry-29-bit-odbiór-rx-wysyłka-tx-bus_off-i-napięcie-mcu-0x104-388-linii)
- [Plik `tests/CMakeLists.txt` — Przepis na zbudowanie wszystkich 62 testów ztest (34 linii)](#plik-testscmakeliststxt--przepis-na-zbudowanie-wszystkich-62-testów-ztest-34-linii)
- [Plik `tests/prj.conf` — Konfiguracja Kconfig projektu testowego (4 linii)](#plik-testsprjconf--konfiguracja-kconfig-projektu-testowego-4-linii)
- [Plik `tests/src/test_fccu_state.c` — 7 testów maszyny stanów i timeoutu CAN 3000 ms (135 linii)](#plik-testssrctest_fccu_statec--7-testów-maszyny-stanów-i-timeoutu-can-3000-ms-135-linii)
- [Plik `tests/src/test_fccu_valves.c` — 11 testów zaworu głównego, Anti-Idiot i auto-purge (TIME/VOLTAGE/BOTH) (193 linii)](#plik-testssrctest_fccu_valvesc--11-testów-zaworu-głównego-anti-idiot-i-auto-purge-timevoltageboth-193-linii)
- [Plik `tests/src/test_fccu_fan.c` — 11 testów wentylatora: PWM, histereza, PID (P/I/D + anti-windup) i awaria NTC (235 linii)](#plik-testssrctest_fccu_fanc--11-testów-wentylatora-pwm-histereza-pid-pid--anti-windup-i-awaria-ntc-235-linii)
- [Plik `tests/src/test_fccu_flow.c` — 7 testów przepływomierza: okres [us], objętość [0,001 Ln], zaokrąglenia i saturacja (111 linii)](#plik-testssrctest_fccu_flowc--7-testów-przepływomierza-okres-us-objętość-0001-ln-zaokrąglenia-i-saturacja-111-linii)
- [Plik `tests/src/test_fccu_scaling.c` — 6 testów przeliczników: dzielniki, ciśnienia LP i HP (350 bar), prąd i krzywa NTC x11 (104 linii)](#plik-testssrctest_fccu_scalingc--6-testów-przeliczników-dzielniki-ciśnienia-lp-i-hp-350-bar-prąd-i-krzywa-ntc-x11-104-linii)
- [Plik `tests/src/test_fccu_events.c` — 6 testów kolejki 16 zdarzeń i atomowej siatki bezpieczeństwa (STOP / PURGE_DONE) (139 linii)](#plik-testssrctest_fccu_eventsc--6-testów-kolejki-16-zdarzeń-i-atomowej-siatki-bezpieczeństwa-stop--purge_done-139-linii)
- [Plik `tests/src/test_fccu_control_loop.c` — 7 testów integracyjnych całej pętli sterowania (z atrapą zegara, sprzętu i Flasha) (481 linii)](#plik-testssrctest_fccu_control_loopc--7-testów-integracyjnych-całej-pętli-sterowania-z-atrapą-zegara-sprzętu-i-flasha-481-linii)
- [Plik `tests/src/test_fccu_can.c` — 7 testów warstwy CAN z atrapą sterownika Zephyra (DEVICE_API) (563 linii)](#plik-testssrctest_fccu_canc--7-testów-warstwy-can-z-atrapą-sterownika-zephyra-device_api-563-linii)
- [Plik `fccu_tester.py` — Kompletna aplikacja diagnostyczna PC (GUI + wątki CAN + automatyczne testy 1–7) (903 linii)](#plik-fccu_testerpy--kompletna-aplikacja-diagnostyczna-pc-gui--wątki-can--automatyczne-testy-17-903-linii)

</details>

### Mapa 11 części dokumentacji

| Część | Temat | Co dokładnie znajdziesz w środku? |
| --- | --- | --- |
| **Część I** | Elementarz od zera (C, elektronika, Zephyr RTOS) | Proste wyjaśnienie każdego pojęcia: zmienne, `static`, `volatile`, atomic, wskaźniki, PWM, ADC, NTC, I2C, CAN, histereza, PID, anti-windup, watchdog. |
| **Część II** | Architektura i decyzje projektowe („Dlaczego tak?”) | Dlaczego podział core/bsp/comm, tabela HAL, kolejka + flagi atomowe, liczby x100/x1000, osobny wątek 100 Hz i rygor `-Werror`. |
| **Część III** | Budowanie i mapa płytki `fccu_v2` (10 plików) | `CMakeLists.txt`, `prj.conf` oraz wszystkie 8 plików z `boards/espressif/fccu_v2/` (YAML, Kconfig, defconfig, `board.cmake`, pinctrl, `.dts`). |
| **Część IV** | Konfiguracja, zdarzenia i start programu (3 pliki) | `src/fccu_config.h`, `src/fccu_events.h`, `src/main.c` — pełny kod i objaśnienie każdej linii. |
| **Część V** | Mózg sterownika — warstwa core/ (11 plików) | `fccu_state`, `fccu_valves`, `fccu_fan`, `fccu_flow`, `fccu_scaling`, `fccu_controller` — pełny kod i objaśnienie każdej linii. |
| **Część VI** | Ręce i zmysły — warstwa sprzętowa bsp/ (12 plików) | `fccu_actuators`, `fccu_button`, `fccu_sensors`, `fccu_storage`, `fccu_watchdog`, `system_status` — pełny kod i objaśnienie każdej linii. |
| **Część VII** | Tłumacz sieci CAN — warstwa comm/ (2 pliki) | `src/comm/fccu_can.h` i `src/comm/fccu_can.c` — pakowanie, rozpakowywanie, filtry, `BUS_OFF`, napięcie MCU `0x104`. |
| **Część VIII** | 62 testy automatyczne — folder `tests/` (10 plików) | `tests/CMakeLists.txt`, `tests/prj.conf` oraz wszystkie 8 plików testowych ztest z atrapami (mockami) CAN, Flash i czujników. |
| **Część IX** | Tester stanowiskowy PC — `fccu_tester.py` (1 plik) | Wszystkie 903 linie aplikacji okienkowej w Pythonie: GUI, wątki CAN, testy automatyczne 1–7 i symulator MCU `0x104`. |
| **Część X** | Obsługa, mapa CAN, komendy, edycja i diagnostyka | Kompletna tabela ramek CAN, wszystkie komendy west/Git/KiTTY/Python, poradnik „Jak zmienić X w kodzie?” i tabela awarii. |
| **Część XI** | Wielki słowniczek pojęć (A–Z) | Wszystkie terminy techniczne i skróty z całego projektu wyjaśnione po ludzku w 1–2 zdaniach. |

---

## Część I. Elementarz od zera: Czego potrzebujesz, zanim przeczytasz pierwszą linijkę kodu

Jeśli nigdy w życiu nie napisałeś ani jednej linijki programu, nie wiesz co oznaczają słowa „`static`”, „`volatile`”, „wskaźnik”, „histereza” albo „anti-windup” — jesteś dokładnie w odpowiednim miejscu. Zanim przejdziemy do rozbioru wszystkich 49 plików projektu FCCU v2, wyjaśnimy sobie po ludzku, na przykładach z codziennego życia, każdy klocek, z którego zbudowany jest ten sterownik.

### 1.1. Czym w ogóle jest ogniwo paliwowe i dlaczego potrzebuje sterownika FCCU?

Wyobraź sobie piec gazowy, tylko zamiast płomienia i dymu w środku zachodzi cicha reakcja chemiczna: z jednej strony podajemy gazowy wodór (H2) z butli, z drugiej zwykłe powietrze z tlenem (O2). Ogniwo paliwowe (Fuel Cell, w skrócie FC) łączy te dwa gazy, wytwarzając prąd elektryczny dla napędu pojazdu, ciepło oraz czystą wodę.

Gdybyśmy po prostu odkręcili butlę z wodorem bez żadnego nadzoru, wydarzyłyby się trzy groźne rzeczy:

- **1. Przegrzanie:** Ogniwo szybko by się przegrzało — dokładnie tak jak silnik samochodu bez chłodnicy i wentylatora.
- **2. Zatykanie wodą i azotem:** Wewnątrz kanałów ogniwa zaczęłaby zbierać się woda i azot z powietrza, które „duszą” reakcję — napięcie spada i pojazd traci moc. Trzeba co kilka–kilkanaście sekund otworzyć na ułamek sekundy (domyślnie 0,1 sekundy = 100 ms) zawór wylotowy, żeby „przedmuchać” śmieci i wodę. Ten krótki strzał nazywamy przedmuchem (purge).
- **3. Bezpieczeństwo wodoru:** W razie awarii komputera głównego pojazdu (MCU), zerwania przewodu albo zwarcia ktoś musi w ułamku sekundy zamknąć główny zawór wodoru, żeby gaz nie uciekał bez kontroli.

Wszystkim tym zajmuje się nasza płytka FCCU v2 (Fuel Cell Control Unit — Sterownik Ogniwa Paliwowego), zbudowana wokół mikrokontrolera ESP32-S3 pracującego pod kontrolą systemu czasu rzeczywistego Zephyr RTOS.

### 1.2. Jak działa mikrokontroler (CPU, RAM, Flash, nóżki GPIO, przerwania)?

- **Procesor (CPU):** „Mózg” wykonujący instrukcje z naszego programu C jedna po drugiej, kilkaset milionów razy na sekundę.
- **Pamięć RAM (ulotna):** „Biurko robocze” lub kartka zapisana ołówkiem. Tu leżą bieżące liczby (temperatura, licznik impulsów, stan zaworu). Po wyłączeniu zasilania RAM całkowicie się czyści.
- **Pamięć Flash i NVS (trwała):** „Szafa z dokumentami” lub zeszyt zapisany długopisem. Tu siedzi sam wgrany program oraz wydzielony kawałek pamięci zwany NVS (Non-Volatile Storage), w którym zapisujemy ustawienia wentylatora i przedmuchu, żeby przetrwały odłączenie akumulatora.
- **Nóżki GPIO:** Fizyczne metalowe nóżki wychodzące z układu ESP32-S3. Każdą nóżkę program może ustawić jako WYJŚCIE (wystaw 3,3 V — otwórz zawór / zapal diodę; wystaw 0 V — zamknij zawór / zgaś diodę) albo jako WEJŚCIE (sprawdź, czy ktoś wcisnął przycisk lub czy przyszedł impuls z przepływomierza).
- **Przerwania sprzętowe (ISR):** Wyobraź sobie, że czytasz książkę (główna pętla programu), ale nagle dzwoni dzwonek do drzwi (impuls z przepływomierza albo wciśnięty przycisk). Kładziesz zakładkę, podbiegasz do drzwi na ułamek sekundy, zapisujesz na karteczce „przyszedł impuls” i wracasz dokładnie do zdania, w którym przerwałeś. W elektronice ten „dzwonek” nazywa się przerwaniem sprzętowym (ISR). Złota zasada: w przerwaniu robimy TYLKO absolutne minimum i natychmiast wracamy — nigdy tam nie czekamy ani nie śpimy!

### 1.3. Podstawy języka C — każdy znaczek i słowo kluczowe wytłumaczone po ludzku

#### Pliki `.h` (nagłówkowe) oraz pliki `.c` (źródłowe)

Wyobraź sobie restaurację. Plik `.h` (header) to MENU na stoliku: inny plik widzi w nim, jakie funkcje istnieją i jakie dane im podać, ale nie musi wiedzieć, jak są napisane w środku. Plik `.c` to KUCHNIA: tam siedzi pełny przepis krok po kroku. Gdy plik A chce skorzystać z funkcji pliku B, wpisuje u góry `#include "B.h"` („podaj mi menu z B”).

#### Linijki zaczynające się od kratki # (Preprocesor)

- **#include:** Dosłownie „wklej tutaj zawartość wskazanego pliku `.h`”. Nawiasy <...> oznaczają plik systemowy z Zephyra; cudzysłów "..." nasz własny plik projektu.
- **`#ifndef` / `#define` / `#endif`:** Strażnik nagłówka: „jeśli NIE przeczytałeś jeszcze tego pliku, zapamiętaj tę etykietę i czytaj dalej aż do `#endif`”. Zapobiega błędom podwójnego wklejenia tego samego pliku `.h`.
- **`#define NAZWA WARTOSC`:** Nadaje czytelne imię liczbie (np. `#define FCCU_CAN_TIMEOUT_MS 3000U`). Przed kompilacją preprocesor podmienia tę nazwę na liczbę w całym projekcie. Zero zgadywania, co znaczy gołe 3000!
- **`#if` / `#ifdef` / `#else` / `#endif`:** Kompilacja warunkowa: jeśli przełącznik ma wartość 1 (np. `#if FCCU_USE_FC_TEMP`), kod trafia do programu; jeśli 0 — zostaje wycięty jeszcze przed kompilacją. Analogicznie `#ifdef CONFIG_ZTEST w`łącza kod testowy TYLKO podczas budowania testów.

#### Typy zmiennych (pudełka na liczby o dokładnie znanym rozmiarze)

| Typ w C | Rozmiar | Zakres liczb | Gdzie i po co w FCCU v2? |
| --- | --- | --- | --- |
| **`bool`** | 1 bajt | `false` (fałsz) / `true` (prawda) | Flagi tak/nie: czy pomiar NTC jest ważny, czy system jest w stanie RUNNING. |
| **`uint8_t`** | 1 bajt | 0 .. 255 | Stany zaworów (0/1), moc wentylatora (0..100%), tryby pracy. |
| **`int16_t`** | 2 bajty | -32 768 .. +32 767 | Temperatura x100 (-5000 = -50,00°C, 4125 = 41,25°C), napięcie, prąd. |
| **`uint16_t`** | 2 bajty | 0 .. 65 535 | Ciśnienie x100 (do 350,00 bar = 35000), wzmocnienia PID, czasy przedmuchu [ms]. |
| **`int32_t`** | 4 bajty | -2,14 mld .. +2,14 mld | Napięcia ADC w mV, obliczenia pośrednie PID (błąd bywa ujemny!). |
| **`uint32_t`** | 4 bajty | 0 .. 4 294 967 295 | Zegar w milisekundach (`k_uptime_get_32`), objętość i przepływ H2 x1000. |
| **`uint64_t` / `int64_t`** | 8 bajtów | Do 18 trylionów | Łączna liczba impulsów przepływomierza i pośrednie mnożenia (zero przepełnień). |
| **`float`** | 4 bajty | Liczby z przecinkiem | WYŁĄCZNIE w obliczeniu nieliniowej krzywej termistora NTC (`calc_fc_temp_x100`). |
| **`size_t` / `ssize_t`** | 4 bajty | Rozmiar w bajtach (`ssize_t` może być <0) | Indeksy pętli po tablicach oraz kody zwrotne funkcji NVS (`nvs_read`/`nvs_write`). |
| **`void`** | brak | — | „Ta funkcja nic nie zwraca” albo „nie przyjmuje żadnych parametrów”. |

> [!TIP]
> **Literki U, ULL, f na końcu liczb (np. `1000U`, `0ULL`, 1.`5f`)**
>
> To podpowiedź typu dla kompilatora: U = bez znaku (unsigned), ULL = 64-bitowa bez znaku, f = ułamek `float`. Przy surowych flagach `-Wall -Wextra -Werror` te dopiski chronią przed błędnym mieszaniem liczb ze znakiem i bez znaku.

#### Najważniejsze słowa kluczowe: static, const, volatile, atomic_t, extern, inline

- **`static`:** „PRYWATNE — tylko dla tego jednego pliku `.c`”. Żaden inny plik nie widzi tej zmiennej ani funkcji. Zapobiega przypadkowemu nadpisaniu i konfliktom nazw.
- **`const`:** „TYLKO DO ODCZYTU — zakaz modyfikacji”. Jeśli funkcja przypadkiem spróbuje zmienić stałą `const`, kompilator od razu przerwie budowanie. Stałe tablice (jak `board_hal`) trafiają do pamięci Flash zamiast RAM.
- **`volatile`:** „UWAGA, MOŻE SIĘ ZMIENIĆ ZNIENACKA Z INNEGO WĄTKU!”. Zabrania kompilatorowi zapamiętywania starej kopii zmiennej w rejestrze procesora — nakazuje za każdym razem czytać ją świeżo z pamięci RAM (używane w `system_status.c` dla `current_status`).
- **`atomic_t` (operacje atomowe):** „OPERACJA NIEPODZIELNA”. Zwykła zmiana zmiennej trwa 3 kroki (odczyt → zmiana → zapis) i przerwanie może wejść w jej środek, psując wynik. Funkcje `atomic_inc()`, `atomic_set()`, `atomic_set_bit()`, `atomic_test_and_clear_bit()` wykonują zmianę jednym niepodzielnym ruchem sprzętowym.
- **`extern`:** „TA ZMIENNA MIESZKA W INNYM PLIKU `.c`”. W `fccu_events.h` piszemy `extern` `struct` `k_msgq` `fccu_event_q`; — informuje to wszystkie pliki, by korzystały z tej jednej globalnej kolejki utworzonej w `main.c`.
- **`static inline`:** Malutka funkcja umieszczona w pliku `.h` (`fccu_event_post`, `fccu_scaling.h`), którą kompilator może wkleić bezpośrednio w miejscu wywołania dla maksymalnej szybkości.

#### Struktury (struct), unie (union), wyliczenia (enum), typedef i wskaźniki (`*`, `&`, `->`, `NULL`)

- **`struct`:** Teczka grupująca kilka powiązanych zmiennych pod jedną nazwą (np. `fccu_fan_ctx_t`).
- **`union`:** Pudełko, w którym różne pola dzielą tę samą pamięć RAM, bo w jednej chwili używasz tylko jednego (w `fccu_event_t` jedno zdarzenie niesie albo komendę wentylatora, albo nastawy zaworu — nigdy oba naraz).
- **`enum` i `typedef`:** Nadaje ludzkie nazwy liczbom (`STATE_INIT=0`, `STATE_RUNNING=2`), a `typedef` pozwala pisać krótko `fccu_state_t` zamiast długiego `enum` `fccu_state`.
- **Wskaźniki (`&`, `*`, `->`, `NULL`):** Wyobraź sobie dom (zmienna) i kartkę z jego adresem (wskaźnik): `&zmienna` = „podaj adres domu”; `*wsk` = „wejdź pod ten adres i zapisz tam wartość”; `wsk->pole` = „otwórz pole struktury pod tym adresem”; `NULL` = „pusta kartka bez adresu” (wejście pod `NULL` zawiesza procesor, dlatego każda nasza funkcja zaczyna się od if (ptr == `NULL`) `return`;).
- **Wskaźnik na funkcję:** Zapis `void` (`*set_fan_duty`)(`uint8_t`); to „gniazdko wtyczkowe” w strukturze HAL — na płytce wpinamy w nie prawdziwy sterownik PWM, a w testach atrapę (mocka)!
- **Operatory logiczne, (? :) i bitowe:** == porównuje równość (pojedyncze = wpisuje wartość!), != różne od, && logiczne I, || logiczne LUB, ! zaprzeczenie (NIE). Zapis (warunek) ? A : B to krótki if/else w jednej linii. Operatory bitowe: << przesuwa bity w lewo, >> w prawo, & (pojedyncze) wycina bity maską, | (pojedyncze) łączy bity/flagi, `BIT(n)` zapala n-ty bit.

> [!WARNING]
> **Dlaczego ZAWSZE odejmujemy czas: (`now_ms` - `start_ms`) >= LIMIT?**
>
> Licznik milisekund `uint32_t` po 49 dniach i 17 godzinach przekręca się z 4 294 967 295 z powrotem na 0 jak licznik kilometrów w aucie. Zapis if (`now_ms` >= `start_ms` + `3000U`) zawiódłby w pobliżu przekręcenia! Natomiast odejmowanie w liczbach bez znaku (`now_ms` - `start_ms`) działa matematycznie BEZBŁĘDNIE nawet przez granicę przepełnienia — co weryfikujemy specjalnymi testami wraparound.

### 1.4. Pojęcia elektroniczne i automatyki — wytłumaczone bez żargonu

- **PWM i wypełnienie (duty cycle):** Procesor nie umie wystawić „pół napięcia”, więc włącza i wyłącza prąd wentylatora 25 000 razy na sekundę (okres 40 000 ns — niesłyszalne dla ucha). Jeśli prąd jest włączony przez 30% czasu, wentylator kręci się płynnie z mocą 30%. Ten procent to wypełnienie (duty cycle).
- **ADC (przetwornik analogowo-cyfrowy):** „Elektroniczny woltomierz” zamieniający napięcie z czujnika (np. 1828 mV) na liczbę. Na płytce mamy wewnętrzny ADC w ESP32-S3 (adc0) oraz dokładny zewnętrzny przetwornik ADS1015 na I2C.
- **Termistor NTC:** Opornik, którego opór MALEJE, gdy rośnie temperatura. W naszym obwodzie (R58 = 10 kΩ, zasilanie 3,3 V, wzmacniacz IC2 x11) odpięty czujnik daje napięcie powyżej 3070 mV — program natychmiast wykrywa to jako awarię czujnika i włącza 100% chłodzenia!
- **I2C:** Dwuprzewodowa „linia telefoniczna” na płytce (SDA = dane, SCL = zegar), gdzie każdy układ ma swój numer telefonu (adres): ADS1015 to `0x48`, czujnik otoczenia BME280 to `0x76` lub `0x77`.
- **Magistrala CAN i plik DBC:** Pancerna dwuprzewodowa sieć samochodowa (CAN-H / CAN-L, 500 kbps) łącząca wszystkie komputery w bolidzie. Komputery wysyłają krótkie „SMS-y” zwane ramkami CAN (u nas 29-bitowe rozszerzone ID, 0–8 bajtów danych). Wspólny plik DBC (`lib-can-definitions`) to słownik mówiący, co znaczy każdy bajt.
- **Histereza:** Dwa różne progi zamiast jednego: w trybie `FAN_MODE_LINEAR` wentylator włącza się na 100% dopiero przy 35°C, ale wyłącza dopiero, gdy temperatura spadnie do 30°C. Między 30 a 35°C panuje „strefa spokoju” — dzięki temu wentylator nie włącza się i nie wyłącza nerwowo co ułamek sekundy przy wahaniach 34,9 / 35,1°C.
- **Regulator PID:** Inteligentny tempomat utrzymujący 30°C jako sumę 3 składników z uchybu (error = temp - 30°C): P (proporcjonalny — siła reakcji na bieżący błąd), I (całkujący — pamięć wcześniejszych błędów, która powoli dokłada mocy, jeśli temp. długo nie chce spaść), D (różniczkujący — szybkość zmiany błędu, która wcześniej przyhamowuje wentylator, gdy temperatura gwałtownie spada).
- **Anti-windup:** „Ochrona przed nakręceniem się sprężyny” w regulatorze PID. Gdy wentylator już kręci na maksymalnych 100%, szybciej nie potrafi. Gdyby człon I mimo to dalej dodawał kolejne błędy, suma urosłaby do gigantycznej liczby i po schłodzeniu ogniwa wentylator wyłby dalej na 100%. Anti-windup cofa dodanie błędu (`pid_integral` -= error), gdy wyjście dotknęło sufitu 100%!
- **Watchdog (WDT):** Sprzętowy „pies stróżujący” ustawiony na 2000 ms. Główna pętla karmi go co ~5 ms (`fccu_watchdog_feed()`). Gdyby program kiedykolwiek zawisł na ponad 2 s, watchdog twardo zrestartuje procesor.
- **Fail-safe:** Zasada bezpiecznej awarii: brak CAN przez 3000 ms → natychmiastowy STOP i odcięcie obu zaworów; awaria czujnika NTC → wymuszenie 100% chłodzenia; przepełniona kolejka zdarzeń → zapasowe bity atomowe gwarantują wykonanie STOP i zamknięcie zaworu purge.

### 1.5. Jak działa Zephyr RTOS w naszym projekcie?

- **Wątki (`K_THREAD_DEFINE`):** Równoległe zadania: główny wątek `main()` (najwyższy priorytet sterowania), wątek `flow_fast_tid` (priorytet 6 — ramka `0x507` co 10 ms) oraz wątek `led_thread_id` (priorytet 7 — mruganie diodą statusu). W Zephyrze mniejsza liczba = ważniejszy wątek.
- **Kolejka komunikatów (`k_msgq`):** Skrzynka pocztowa (FIFO, 16 miejsc) bezpiecznie przekazująca zdarzenia z przerwań CAN, przycisku i timera do jednej pętli w `main()`.
- **Opóźnione zadania (`k_work_delayable`):** Nieblokujące budziki uruchamiane w systemowym wątku roboczym (System Workqueue): zamykają zawór purge po 100 ms oraz eliminują drgania styków przycisku po 25 ms bez zatrzymywania procesora.
- **Devicetree i Kconfig:** Pliki `.dts`/`.dtsi` opisują mapę pinów płytki, a `prj.conf` i Kconfig to tablica przełączników włączanych sterowników Zephyra.

---

## Część II. Architektura projektu i decyzje projektowe („Dlaczego tak, a nie inaczej?”)

Każde rozwiązanie w tym kodzie ma konkretny powód inżynierski — poznanie tych 6 zasad sprawi, że czytając pliki źródłowe, będziesz dokładnie rozumieć nie tylko CO kod robi, ale też DLACZEGO został napisany właśnie w ten sposób.

| Warstwa | Rola | Co wolno w środku? | Czego NIE wolno? |
| --- | --- | --- | --- |
| **`src/core`/** | Mózg i matematyka | Maszyna stanów, zawory, PID, przepływ, skalowanie, główny kontroler. | ZERO bezpośredniego dotykania GPIO, ADC, I2C, CAN czy Flasha ESP32. |
| **`src/bsp`/** | Ręce, oczy i uszy | Rozmowa ze sterownikami Zephyra: zawory, PWM, przycisk, czujniki, NVS, WDT, LED. | Nie podejmuje decyzji biznesowych (nie wie, kiedy włączyć auto-purge ani PID). |
| **`src/comm`/** | Tłumacz CAN | Pakowanie/rozpakowywanie ramek `candef.h`, filtry RX, obsługa `BUS_OFF`. | Nie steruje zaworami ani wentylatorem bezpośrednio — wysyła zdarzenia do kolejki. |
| **`src/main.c`** | Dyrygent startu | Inicjalizuje sprzęt, spina core z bsp/comm tablicą `board_hal`, kręci pętlą. | Nie miesza logiki biznesowej ze sprzętem (logika jest w `fccu_controller.c`). |

- **1. Wstrzykiwanie zależności (HAL):** Wydzieliliśmy logikę pętli głównej z `main.c` do `src/core/fccu_controller.c` i oddzieliliśmy ją od sprzętu tabelą 14 wskaźników na funkcje (`fccu_controller_hal_t`). Na ESP32-S3 wpinamy prawdziwy sprzęt (`board_hal`), a w testach QEMU atrapy (`mock_hal`). Dzięki temu testujemy DOKŁADNIE TEN SAM plik kontrolera, który jeździ w bolidzie!
- **2. Kolejka + zapasowe flagi atomowe:** Gdyby burza ramek CAN zapchała 16-elementową kolejkę `fccu_event_q`, funkcja `fccu_event_post()` zapala niepodzielne bity w `fccu_crit_flags` dla STOP i `PURGE_TIMEOUT`. Pętla główna reaguje na nie natychmiast (`K_NO_WAIT`), więc rozkaz awaryjnego zatrzymania ani zamknięcie zaworu nigdy nie mogą zaginąć.
- **3. Kolejność zadań w pętli:** W `fccu_controller_tick()` pomiar temperatury NTC (100 ms) stoi CELOWO PRZED krokiem wentylatora (50 ms) — dzięki temu wykrycie awarii termistora natychmiast (w tym samym ticku, bez 50 ms opóźnienia!) wymusza 100% chłodzenia.
- **4. Osobny wątek 100 Hz bez dryfu:** Wątek `flow_fast_tid` nadaje ramkę `0x507` dokładnie co 10 ms (harmonogram bez dryfu `next_tick_ms` += 10), więc wolniejszy odczyt I2C BME280 albo zapis do Flasha w `main()` nie szarpie rytmem szybkiej telemetrii.
- **5. Arytmetyka całkowita zamiast `float`:** Wartości x100 / x1000 (np. 3250 = 32,50°C, 1000 = 1,000 Ln) pasują 1:1 do ramek CAN (DBC), nie mają błędów zaokrągleń binarnych i oszczędzają pamięć (jedyny uzasadniony `float` to logarytm krzywej NTC w `calc_fc_temp_x100`).
- **6. Rygor `-Werror` i 62 testy automatyczne:** Oba `CMakeLists.txt` wymuszają `-Wall -Wextra -Werror` (każde ostrzeżenie zatrzymuje budowanie), a 62 testy ztest uruchamiane w 0,07 s w QEMU pilnują, by żadna przyszła poprawka nie zepsuła bezpieczeństwa.

---

## Część III. Budowanie programu i mapa płytki fccu_v2 (10 plików — linijka po linijce)

Zanim procesor wykona choć jedną linijkę kodu C, system budowania (CMake + West + Zephyr) musi wiedzieć: jakie pliki skompilować, jakie sterowniki włączyć, jaki to układ scalony i do której fizycznej nóżki przylutowano każdy element płytki. Poniżej omawiamy dosłownie wszystkie 10 plików budowania i definicji płytki.

---

### Plik `CMakeLists.txt` — Przepis na zbudowanie głównego programu (35 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `CMakeLists.txt`
>
> - **Po co ten plik istnieje:** Instrukcja dla CMake (uruchamianego przez `west build`): wskazuje płytkę docelową `fccu_v2`, katalogi nagłówków `.h`, wszystkie 13 plików źródłowych `.c` oraz rygorystyczne flagi kompilatora.
> - **Dlaczego napisano go właśnie tak:** Ustawienie domyślnej płytki i `BOARD_ROOT` pozwala budować prostym '`west build`', a flagi `-Wall -Wextra -Werror` gwarantują zero ostrzeżeń.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Polecenie `west build` natychmiast się wysypie — projekt w ogóle nie da się skompilować.

#### `CMakeLists.txt` (linie 1–9): Wersja CMake, katalog płytki, wybór ESP32-S3 i załadowanie Zephyra

**Kod źródłowy:** `CMakeLists.txt` (linie 1–9)

```cmake
   1 | cmake_minimum_required(VERSION 3.20.0)
   2 | 
   3 | list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
   4 | set(BOARD fccu_v2/esp32s3/procpu CACHE STRING "Zephyr target board")
   5 | 
   6 | find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
   7 | 
   8 | project(Inzynierka)
   9 | 
```

**Co robi ten fragment jako całość:** Konfiguruje środowisko budowania i wiąże projekt z Zephyr RTOS.

- **Linia 1 (`cmake_minimum_required`):** Wymaga CMake w wersji co najmniej 3.20.0.
- **Linia 3 (`list(APPEND BOARD_ROOT ...)`):** Dodaje katalog główny projektu do listy ścieżek, w których Zephyr szuka niestandardowych płytek (nasz folder boards/espressif/`fccu_v2`).
- **Linia 4 (`set(BOARD fccu_v2/esp32s3/procpu ...)`):** Ustawia domyślną płytkę docelową: główny rdzeń PROCPU układu ESP32-S3 na płytce `fccu_v2`.
- **Linia 6 (`find_package(Zephyr REQUIRED ...)`):** Odnajduje i ładuje rdzeń Zephyr RTOS ze zmiennej `ZEPHYR_BASE`.
- **Linia 8 (`project(Inzynierka)`):** Nadaje nazwę projektowi i inicjalizuje kompilator C.

#### `CMakeLists.txt` (linie 10–17): Katalogi z plikami nagłówkowymi (`.h`)

**Kod źródłowy:** `CMakeLists.txt` (linie 10–17)

```cmake
  10 | target_include_directories(app PRIVATE
  11 |         src
  12 |         src/core
  13 |         src/bsp
  14 |         src/comm
  15 |         "${CMAKE_CURRENT_SOURCE_DIR}/../lib-can-definitions"
  16 | )
  17 | 
```

**Co robi ten fragment jako całość:** Lista folderów przeszukiwanych przy `#include "..."`.

- **Linia 10 (`target_include_directories`):** Dodaje foldery wyszukiwania nagłówków wyłącznie dla aplikacji 'app' (PRIVATE).
- **Linie 11–14 (src, `src/core`, `src/bsp`, `src/comm`):** Umożliwiają krótkie i pełne ścieżki #include w całym projekcie.
- **Linia 15 (`../lib-can-definitions`):** Podłącza wspólne repozytorium koła z wygenerowanym plikiem `candef.h`.

#### `CMakeLists.txt` (linie 18–35): Lista kompilowanych plików `.c` i rygorystyczne flagi kompilatora

**Kod źródłowy:** `CMakeLists.txt` (linie 18–35)

```cmake
  18 | target_sources(app PRIVATE
  19 |         src/main.c
  20 |         src/core/fccu_controller.c
  21 |         src/core/fccu_state.c
  22 |         src/core/fccu_valves.c
  23 |         src/core/fccu_fan.c
  24 |         src/core/fccu_flow.c
  25 |         src/bsp/fccu_actuators.c
  26 |         src/bsp/fccu_button.c
  27 |         src/bsp/fccu_sensors.c
  28 |         src/bsp/fccu_storage.c
  29 |         src/bsp/system_status.c
  30 |         src/bsp/fccu_watchdog.c
  31 |         src/comm/fccu_can.c
  32 | )
  33 | 
  34 | # Rygorystyczna kontrola jakości kodu aplikacji
  35 | target_compile_options(app PRIVATE -Wall -Wextra -Werror)
```

**Co robi ten fragment jako całość:** Wskazuje wszystkie 13 plików źródłowych firmware'u oraz włącza kontrolę jakości kodu.

- **Linia 18 (`target_sources`):** Lista plików `.c` kompilowanych do docelowego pliku binarnego.
- **Linia 19 (`src/main.c`):** Punkt startowy programu i definicje kolejki oraz wątku 100 Hz.
- **Linie 20–24 (`src/core/*.c`):** Wszystkie 5 plików logiki: controller, state, valves, fan, flow (`fccu_scaling.h` jest nagłówkiem `static inline`).
- **Linie 25–30 (`src/bsp/*.c`):** Wszystkie 6 plików sterowników płytki: actuators, button, sensors, storage, `system_status`, watchdog.
- **Linia 31 (`src/comm/fccu_can.c`):** Warstwa komunikacji CAN.
- **Linie 34–35 (`target_compile_options` ... `-Wall -Wextra -Werror`):** Włącza wszystkie ostrzeżenia kompilatora i zamienia każde z nich w błąd przerywający kompilację.

---

### Plik `prj.conf` — Tablica przełączników funkcji Zephyra (Kconfig) (35 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `prj.conf`
>
> - **Po co ten plik istnieje:** Włącza dokładnie te sterowniki i usługi Zephyra, z których korzysta nasz firmware (konsola USB, logi, CAN + recovery, I2C, GPIO, PWM, ADC, BME280, Watchdog, Flash + NVS, sterta 4096 B).
> - **Dlaczego napisano go właśnie tak:** Zephyr wyłącza wszystko, czego nie poprosisz — dzięki temu plik binarny jest mały i szybki. Jawne `CONFIG_HEAP_MEM_POOL_SIZE=4096` ucisza ostrzeżenie CMake (2048 < 4096).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Wyłączenie któregoś z wpisów (np. `CONFIG_CAN=y` lub `CONFIG_NVS=y`) spowoduje natychmiastowy błąd kompilacji lub brak działania danej funkcji.

#### `prj.conf` (linie 1–10): Konsola szeregowa i logowanie

**Kod źródłowy:** `prj.conf` (linie 1–10)

```ini
   1 | # --- KONSOLA I LOGOWANIE ---
   2 | CONFIG_SERIAL=y
   3 | CONFIG_CONSOLE=y
   4 | CONFIG_UART_CONSOLE=y
   5 | CONFIG_LOG=y
   6 | 
   7 | # --- OBSŁUGA UART/USB DLA ESP32 ---
   8 | # CONFIG_UART_ESP32=y
   9 | # CONFIG_UART_INTERRUPT_DRIVEN=y
  10 | 
```

**Co robi ten fragment jako całość:** Umożliwia podgląd logów `LOG_INF`/WRN/ERR w KiTTY po kablu USB.

- **Linie 2–5 (SERIAL, CONSOLE, UART_CONSOLE, LOG):** Włączają konsolę tekstową oraz podsystem logowania Zephyra.
- **Linie 7–9 (# `CONFIG_UART_ESP32` ...):** Zakomentowane stare opcje — na `fccu_v2` konsola idzie przez wbudowany port `usb_serial`.

#### `prj.conf` (linie 11–27): Magistrale, peryferia sprzętowe, czujniki i Watchdog

**Kod źródłowy:** `prj.conf` (linie 11–27)

```ini
  11 | # --- KOMUNIKACJA ---
  12 | CONFIG_CAN=y
  13 | CONFIG_I2C=y
  14 | CONFIG_CAN_MANUAL_RECOVERY_MODE=y
  15 | 
  16 | # --- PERYFERIA SPRZĘTOWE ---
  17 | CONFIG_GPIO=y
  18 | CONFIG_PWM=y
  19 | CONFIG_ADC=y
  20 | 
  21 | # --- CZUJNIKI ---
  22 | CONFIG_SENSOR=y
  23 | CONFIG_BME280=y
  24 | 
  25 | # --- BEZPIECZEŃSTWO ---
  26 | CONFIG_WATCHDOG=y
  27 | 
```

**Co robi ten fragment jako całość:** Włącza obsługę sprzętu płytki.

- **Linie 12–14 (CAN, I2C, `CAN_MANUAL_RECOVERY_MODE`):** Włączają kontroler CAN (TWAI), I2C (ADS1015/BME280) oraz funkcję `can_recover()` do podnoszenia magistrali po `BUS_OFF`.
- **Linie 17–19 (GPIO, PWM, ADC):** Włączają nóżki cyfrowe, generator PWM wentylatora oraz przetworniki ADC.
- **Linie 22–23 (SENSOR, BME280):** Włączają API czujników Zephyra oraz sterownik Bosch BME280/BMP280.
- **Linia 26 (`CONFIG_WATCHDOG=y`):** Włącza sprzętowy watchdog chroniący przed zawieszeniem programu.

#### `prj.conf` (linie 28–35): Pamięć nieulotna Flash/NVS i rozmiar sterty

**Kod źródłowy:** `prj.conf` (linie 28–35)

```ini
  28 | # --- PAMIĘĆ NIEULOTNA (FLASH / NVS) ---
  29 | CONFIG_FLASH=y
  30 | CONFIG_FLASH_PAGE_LAYOUT=y
  31 | CONFIG_FLASH_MAP=y
  32 | CONFIG_NVS=y
  33 | 
  34 | # UCISZENIE OSTRZEZENIA OD WEST
  35 | CONFIG_HEAP_MEM_POOL_SIZE=4096
```

**Co robi ten fragment jako całość:** Zapewnia trwałe zapamiętywanie ustawień po wyłączeniu zasilania.

- **Linie 29–32 (FLASH, FLASH_PAGE_LAYOUT, FLASH_MAP, NVS):** Włączają obsługę pamięci Flash, odczyt rozmiaru sektorów, mapę partycji oraz system plików NVS.
- **Linia 35 (`CONFIG_HEAP_MEM_POOL_SIZE=4096`):** Ustawia stertę systemową na 4 KB zgodnie z wymaganiem płytki (brak ostrzeżeń przy `west build`).

---

### Plik `boards/espressif/fccu_v2/board.yml` — Dowód osobisty płytki fccu_v2 dla Zephyra 4.x (6 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/board.yml`
>
> - **Po co ten plik istnieje:** Rejestruje nazwę płytki (`fccu_v2`), twórcę (hydrogreen) i układ SoC (esp32s3).
> - **Dlaczego napisano go właśnie tak:** Wymagany format definicji płytek v2 w nowoczesnym Zephyrze.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** `west build` zgłosi błąd, że płytka `fccu_v2` nie istnieje.

#### `boards/espressif/fccu_v2/board.yml` (linie 1–6): Metadane płytki w YAML

**Kod źródłowy:** `boards/espressif/fccu_v2/board.yml` (linie 1–6)

```yaml
   1 | board:
   2 |   name: fccu_v2
   3 |   full_name: Hydrogreen-FCCU-V2
   4 |   vendor: hydrogreen
   5 |   socs:
   6 |     - name: esp32s3
```

**Co robi ten fragment jako całość:** Definiuje nazwę płytki i wlutowany mikrokontroler.

- **Linie 1–4 (board, name, `full_name`, vendor):** Nazwa techniczna '`fccu_v2`', pełna 'Hydrogreen-FCCU-V2', twórca 'hydrogreen'.
- **Linie 5–6 (socs: - name: esp32s3):** Wskazuje układ Espressif ESP32-S3 (z rdzeniem głównym procpu).

---

### Plik `boards/espressif/fccu_v2/fccu_v2.yaml` — Metadane architektury dla narzędzia Twister i IDE (7 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/fccu_v2.yaml`
>
> - **Po co ten plik istnieje:** Informuje narzędzia testowe i edytory (CLion/VS Code) o typie urządzenia (mcu), architekturze (xtensa) i wspieranych kompilatorach.
> - **Dlaczego napisano go właśnie tak:** Standardowy plik katalogu płytki Zephyra.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Narzędzie Twister oraz niektóre wtyczki IDE nie rozpoznają architektury płytki.

#### `boards/espressif/fccu_v2/fccu_v2.yaml` (linie 1–7): Identyfikator, architektura i zestaw kompilatorów

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2.yaml` (linie 1–7)

```yaml
   1 | identifier: fccu_v2
   2 | name: Hydrogreen-FCCU-V2
   3 | type: mcu
   4 | arch: xtensa
   5 | toolchain:
   6 |   - zephyr
   7 |   - xtools
```

**Co robi ten fragment jako całość:** Podstawowa wizytówka sprzętowa płytki.

- **Linie 1–4 (identifier, name, type, arch):** Płytka `fccu_v2` to mikrokontroler (mcu) o architekturze Xtensa (ESP32-S3).
- **Linie 5–7 (toolchain: zephyr, xtools):** Wspiera kompilatory z Zephyr SDK.

---

### Plik `boards/espressif/fccu_v2/Kconfig` — Wymóg minimalnej sterty zgłaszany przez płytkę (3 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/Kconfig`
>
> - **Po co ten plik istnieje:** Informuje system Kconfig, że płytka `fccu_v2` potrzebuje co najmniej 4096 bajtów w puli sterty systemowej.
> - **Dlaczego napisano go właśnie tak:** Chroni sterowniki Espressif przed brakiem pamięci dynamicznej przy starcie.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Domyślna sterta byłaby zbyt mała i sterowniki mogłyby nie wystartować.

#### `boards/espressif/fccu_v2/Kconfig` (linie 1–3): HEAP_MEM_POOL_ADD_SIZE_BOARD

**Kod źródłowy:** `boards/espressif/fccu_v2/Kconfig` (linie 1–3)

```kconfig
   1 | config HEAP_MEM_POOL_ADD_SIZE_BOARD
   2 |     int
   3 |     default 4096
```

**Co robi ten fragment jako całość:** Trzy linijki definiujące domyślny wymóg 4 KB sterty.

- **Linie 1–3 (config / int / default 4096):** Wymusza minimum 4096 bajtów w puli pamięci sterty.

---

### Plik `boards/espressif/fccu_v2/Kconfig.fccu_v2` — Łącznik płytki z układem SOC_ESP32S3 (3 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/Kconfig.fccu_v2`
>
> - **Po co ten plik istnieje:** Automatycznie wybiera obsługę układu ESP32-S3 oraz rdzenia PROCPU po wybraniu płytki `BOARD_FCCU_V2`.
> - **Dlaczego napisano go właśnie tak:** Obowiązkowy plik Kconfig.`<board>` w architekturze płytek Zephyra.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kconfig nie załaduje plików startowych i rejestrów ESP32-S3.

#### `boards/espressif/fccu_v2/Kconfig.fccu_v2` (linie 1–3): Wybór układu SoC i rdzenia PROCPU

**Kod źródłowy:** `boards/espressif/fccu_v2/Kconfig.fccu_v2` (linie 1–3)

```kconfig
   1 | config BOARD_FCCU_V2
   2 |     select SOC_ESP32S3
   3 |     select SOC_ESP32S3_PROCPU if BOARD_FCCU_V2_ESP32S3_PROCPU
```

**Co robi ten fragment jako całość:** Powiązanie symbolu płytki z procesorem.

- **Linia 1 (config `BOARD_FCCU_V2`):** Symbol konfiguracyjny naszej płytki.
- **Linia 2 (select `SOC_ESP32S3`):** Włącza wsparcie dla ESP32-S3.
- **Linia 3 (select `SOC_ESP32S3_PROCPU` if ...):** Wybiera główny rdzeń PROCPU.

---

### Plik `boards/espressif/fccu_v2/fccu_v2_procpu_defconfig` — Bazowe opcje Kconfig każdej aplikacji na fccu_v2 (9 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/fccu_v2_procpu_defconfig`
>
> - **Po co ten plik istnieje:** Ustawia podstawowy zestaw funkcji (stos 2 KB, konsola, zegary, GPIO) przed nałożeniem pliku `prj.conf` konkretnej aplikacji.
> - **Dlaczego napisano go właśnie tak:** Gwarantuje, że nawet minimalny program lub zestaw testów ztest ma od razu działającą konsolę i zegary.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Każdy projekt budowany na tę płytkę musiałby ręcznie wpisywać podstawową konfigurację zegarów i stosu.

#### `boards/espressif/fccu_v2/fccu_v2_procpu_defconfig` (linie 1–9): Domyślna konfiguracja rdzenia PROCPU

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu_defconfig` (linie 1–9)

```ini
   1 | # SPDX-License-Identifier: Apache-2.0
   2 | 
   3 | CONFIG_MAIN_STACK_SIZE=2048
   4 | CONFIG_CONSOLE=y
   5 | CONFIG_SERIAL=y
   6 | CONFIG_UART_CONSOLE=y
   7 | CONFIG_GPIO=y
   8 | CONFIG_CLOCK_CONTROL=y
   9 | CONFIG_HEAP_MEM_POOL_SIZE=2048
```

**Co robi ten fragment jako całość:** Siedem opcji bazowych płytki.

- **Linia 3 (`CONFIG_MAIN_STACK_SIZE=2048`):** 2048 bajtów stosu dla wątku `main()`.
- **Linie 4–6 (CONSOLE, SERIAL, UART_CONSOLE):** Domyślnie włączona konsola tekstowa.
- **Linie 7–8 (GPIO, CLOCK_CONTROL):** Podstawowe sterowniki pinów i zegarów CPU.
- **Linia 9 (`CONFIG_HEAP_MEM_POOL_SIZE=2048`):** Bazowa sterta (w `prj.conf` głównego programu podniesiona jawnie do 4096).

---

### Plik `boards/espressif/fccu_v2/board.cmake` — Konfiguracja wgrywania (west flash) i debuggera OpenOCD (16 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/board.cmake`
>
> - **Po co ten plik istnieje:** Konfiguruje narzędzia do programowania ESP32-S3 (esptool przez USB oraz OpenOCD przez wbudowany USB-JTAG).
> - **Dlaczego napisano go właśnie tak:** Łączy standardowe skrypty Zephyra dla ESP32 z obsługą sprzętowego debugowania krok po kroku.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kod by się skompilował, ale polecenia '`west flash`' i '`west debug`' nie wiedziałyby, jak zaprogramować płytkę.

#### `boards/espressif/fccu_v2/board.cmake` (linie 1–16): Wyszukanie OpenOCD i dołączenie skryptów flashowania

**Kod źródłowy:** `boards/espressif/fccu_v2/board.cmake` (linie 1–16)

```cmake
   1 | # SPDX-License-Identifier: Apache-2.0
   2 | 
   3 | if(NOT "${OPENOCD}" MATCHES "^${ESPRESSIF_TOOLCHAIN_PATH}/.*")
   4 |     set(OPENOCD OPENOCD-NOTFOUND)
   5 | endif()
   6 | find_program(OPENOCD openocd PATHS
   7 |         ${ESPRESSIF_TOOLCHAIN_PATH}/openocd-esp32/bin
   8 |         ${ZEPHYR_SDK_INSTALL_DIR}/hosttools/openocd/bin
   9 |         NO_DEFAULT_PATH)
  10 | 
  11 | board_runner_args(openocd --config "interface/esp_usb_jtag.cfg")
  12 | board_runner_args(openocd --config "target/esp32s3.cfg")
  13 | board_runner_args(openocd --cmd-pre-init "init")
  14 | 
  15 | include(${ZEPHYR_BASE}/boards/common/esp32.board.cmake)
  16 | include(${ZEPHYR_BASE}/boards/common/openocd.board.cmake)
```

**Co robi ten fragment jako całość:** Konfiguruje ścieżkę i parametry OpenOCD oraz dołącza wspólne skrypty ESP32.

- **Linie 3–9 (`find_program(OPENOCD ...)`):** Szuka właściwej wersji OpenOCD z obsługą ESP32-S3 (najpierw w toolchainie Espressif, potem w Zephyr SDK).
- **Linie 11–13 (`board_runner_args(openocd ...)`):** Przekazuje konfigurację interfejsu USB-JTAG (`esp_usb_jtag.cfg`) i układu (`esp32s3.cfg`).
- **Linie 15–16 (`include(...)`):** Dołącza gotowe definicje runnerów esptool (`west flash`) i openocd (`west debug`).

---

### Plik `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` — Mapa przypisania funkcji wewnętrznych do fizycznych nóżek GPIO (Pinmux) (133 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi`
>
> - **Po co ten plik istnieje:** Przypisuje sygnały UART, `I2C0` (SDA=`GPIO35`, SCL=`GPIO34`), CAN/TWAI (TX=`GPIO39`, RX=`GPIO40`) oraz PWM/LEDC0 (CH0=`GPIO37`) do dokładnych nóżek ESP32-S3 ze schematu PCB.
> - **Dlaczego napisano go właśnie tak:** Wydzielenie pinmuxa do osobnego pliku `.dtsi` utrzymuje porządek i pozwala łatwo zmienić piny w kolejnej rewizji płytki.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Plik `fccu_v2_procpu.dts` nie skompiluje się z powodu brakujących etykiet (`&i2c0_default`, `&twai_default`, `&ledc0_default`, `&uart0_default`).

#### `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 1–27): Nagłówki definicji pinów oraz mapowanie UART0 i UART1

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 1–27)

```dts
   1 | #include <zephyr/dt-bindings/pinctrl/esp-pinctrl-common.h>
   2 | #include <dt-bindings/pinctrl/esp32s3-pinctrl.h>
   3 | #include <zephyr/dt-bindings/pinctrl/esp32s3-gpio-sigmap.h>
   4 | 
   5 | &pinctrl {
   6 |     uart0_default: uart0_default {
   7 |         group1 {
   8 |             pinmux = <UART0_TX_GPIO43>;
   9 |             output-high;
  10 |         };
  11 |         group2 {
  12 |             pinmux = <UART0_RX_GPIO44>;
  13 |             bias-pull-up;
  14 |         };
  15 |     };
  16 | 
  17 |     uart1_default: uart1_default {
  18 |         group1 {
  19 |             pinmux = <UART1_TX_GPIO17>;
  20 |             output-high;
  21 |         };
  22 |         group2 {
  23 |             pinmux = <UART1_RX_GPIO18>;
  24 |             bias-pull-up;
  25 |         };
  26 |     };
  27 | 
```

**Co robi ten fragment jako całość:** Dołącza słowniki pinów ESP32-S3 i definiuje piny portów szeregowych.

- **Linie 1–3 (#include ...):** Makra z numerami sygnałów wewnętrznych ESP32-S3.
- **Linie 5–15 (`&pinctrl` / `uart0_default`):** `UART0`: TX na `GPIO43` (output-high), RX na `GPIO44` (bias-pull-up).
- **Linie 17–26 (`uart1_default`):** Zapasowa definicja `UART1` (`GPIO17`/18).

#### `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 28–47): Magistrale I2C0 (aktywna!) i I2C1 (wyłączona)

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 28–47)

```dts
  28 |     i2c0_default: i2c0_default {
  29 |         group1 {
  30 |             pinmux = <I2C0_SDA_GPIO35>,
  31 |                      <I2C0_SCL_GPIO34>;
  32 |             bias-pull-up;
  33 |             drive-open-drain;
  34 |             output-high;
  35 |         };
  36 |     };
  37 | 
  38 |     i2c1_default: i2c1_default {
  39 |         group1 {
  40 |             pinmux = <I2C1_SDA_GPIO4>,
  41 |                      <I2C1_SCL_GPIO5>;
  42 |             bias-pull-up;
  43 |             drive-open-drain;
  44 |             output-high;
  45 |         };
  46 |     };
  47 | 
```

**Co robi ten fragment jako całość:** Piny magistrali I2C dla przetwornika ADS1015 i czujnika BME280.

- **Linie 28–36 (`i2c0_default`):** KLUCZOWE! SDA = `GPIO35`, SCL = `GPIO34`, tryb otwartego drenu (drive-open-drain), podciągnięcie (bias-pull-up), spoczynkowy stan wysoki (output-high). Nie zamieniaj tych pinów!
- **Linie 38–46 (`i2c1_default`):** Definicja `I2C1` (`GPIO4`/5) — kontroler `&i2c1` jest wyłączony w `.dts`.

#### `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 48–91): Zapasowe definicje I2S0, I2S1 i SPI2

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 48–91)

```dts
  48 |     i2s0_default: i2s0_default {
  49 |         group1 {
  50 |             pinmux = <I2S0_MCLK_GPIO4>,
  51 |                      <I2S0_O_WS_GPIO5>,
  52 |                      <I2S0_O_BCK_GPIO6>,
  53 |                      <I2S0_O_SD_GPIO7>,
  54 |                      <I2S0_I_WS_GPIO15>,
  55 |                      <I2S0_I_BCK_GPIO16>;
  56 |             output-enable;
  57 |         };
  58 |         group2 {
  59 |             pinmux = <I2S0_I_SD_GPIO17>;
  60 |             input-enable;
  61 |         };
  62 |     };
  63 | 
  64 |     i2s1_default: i2s1_default {
  65 |         group1 {
  66 |             pinmux = <I2S1_MCLK_GPIO18>,
  67 |                      <I2S1_O_WS_GPIO8>,
  68 |                      <I2S1_O_BCK_GPIO3>,
  69 |                      <I2S1_O_SD_GPIO9>,
  70 |                      <I2S1_I_WS_GPIO10>,
  71 |                      <I2S1_I_BCK_GPIO11>;
  72 |             output-enable;
  73 |         };
  74 |         group2 {
  75 |             pinmux = <I2S1_I_SD_GPIO12>;
  76 |             input-enable;
  77 |         };
  78 |     };
  79 | 
  80 |     spim2_default: spim2_default {
  81 |         group1 {
  82 |             pinmux = <SPIM2_MISO_GPIO13>,
  83 |                      <SPIM2_SCLK_GPIO12>,
  84 |                      <SPIM2_CSEL_GPIO10>;
  85 |         };
  86 |         group2 {
  87 |             pinmux = <SPIM2_MOSI_GPIO11>;
  88 |             output-low;
  89 |         };
  90 |     };
  91 | 
```

**Co robi ten fragment jako całość:** Pozostałość szablonu płytki; same kontrolery mają `status = "disabled"` w `.dts`.

- **Linie 48–90 (i2s0, i2s1, spim2):** Nieużywane w FCCU v2 — nie zajmują zasobów ani pinów.

#### `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 92–133): Magistrala CAN (TWAI) oraz kanały PWM wentylatora (LEDC0)

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (linie 92–133)

```dts
  92 | 
  93 |     twai_default: twai_default {
  94 |         group1 {
  95 |             //Oryginalne fccu_v2
  96 |             pinmux = <TWAI_TX_GPIO39>;
  97 | 
  98 |             //esp32s3 super mini
  99 | //            pinmux = <TWAI_TX_GPIO4>;
 100 |             output-high; //Wymuszenie nadawania (wyjscie)
 101 |         };
 102 |         group2 {
 103 |             //Oryginalne fccu_v2
 104 |             pinmux = <TWAI_RX_GPIO40>;
 105 | 
 106 |             //esp32s3 super mini
 107 | //            pinmux = <TWAI_RX_GPIO5>;
 108 |             bias-pull-up; //Podciagniecie do wejscia
 109 |         };
 110 |     };
 111 | 
 112 |     //    mcpwm0_default: mcpwm0_default {
 113 |     //        group1 {
 114 |     //            pinmux = <MCPWM0_OUT0A_GPIO0>,
 115 |     //                     <MCPWM0_OUT0B_GPIO2>,
 116 |     //                     <MCPWM0_OUT1A_GPIO4>;
 117 |     //            output-enable;
 118 |     //        };
 119 |     //        group2 {
 120 |     //            pinmux = <MCPWM0_CAP0_GPIO5>;
 121 |     //        };
 122 |     //    };
 123 | 
 124 |     ledc0_default: ledc0_default {
 125 |         group1 {
 126 |             pinmux = <LEDC_CH0_GPIO37>,
 127 |                      <LEDC_CH1_GPIO17>,
 128 |                      <LEDC_CH2_GPIO4>;
 129 |             output-enable;
 130 |         };
 131 |     };
 132 | };
 133 | 
```

**Co robi ten fragment jako całość:** Dwa kluczowe bloki wykonawcze: sieć pojazdu i sterowanie obrotami wentylatora.

- **Linie 93–110 (`twai_default`):** CAN/TWAI dla płytki `fccu_v2`: TX = `GPIO39` (output-high), RX = `GPIO40` (bias-pull-up). Zakomentowane `GPIO4`/5 to historyczne piny testowej płytki Super Mini.
- **Linie 112–122 (// `mcpwm0_default`):** Zakomentowany, nieużywany blok innego generatora PWM.
- **Linie 124–132 (`ledc0_default`):** Kanały PWM: CH0 = `GPIO37` (wentylator `fan_pwm0`!), CH1 = `GPIO17` (`driver_pwm0`), CH2 = `GPIO4`, z output-enable. Musi pozostać wewnątrz `&pinctrl` { ... };!

---

### Plik `boards/espressif/fccu_v2/fccu_v2_procpu.dts` — Główna mapa urządzeń całej płytki FCCU v2 (Devicetree) (325 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts`
>
> - **Po co ten plik istnieje:** Kompletny opis elektroniki płytki: pamięć Flash 8 MB, konsola USB, zawory, przycisk, przepływomierz, dioda LED, 8 kanałów ADC (ESP32 + ADS1015), BME280, CAN 500 kbps, Watchdog i PWM 25 kHz.
> - **Dlaczego napisano go właśnie tak:** Dzięki Devicetree kod C pobiera urządzenia po czytelnych etykietach (`main_valve0`, `flow_meter_0`, `temp_sensor`) sprawdzanych już w czasie kompilacji.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Żaden plik warstwy bsp/ ani comm/ nie skompiluje się bez definicji swoich urządzeń w tym pliku.

#### `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 1–45): Nagłówki SoC, aliasy i węzeł chosen

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 1–45)

```dts
   1 | /dts-v1/;
   2 | 
   3 | //#include <espressif/esp32s3/esp32s3_wroom_n8.dtsi>
   4 | #include <espressif/esp32s3/esp32s3.dtsi>
   5 | #include "fccu_v2-pinctrl.dtsi"
   6 | #include <espressif/partitions_0x0_amp.dtsi>
   7 | 
   8 | 
   9 | / {
  10 |     model = "Hydrogreen FCCU-V2 board";
  11 |     compatible = "hydrogreen,fccu_v2";
  12 | 
  13 |     aliases {
  14 |         i2c-0 = &i2c0;
  15 |         watchdog0 = &wdt0;
  16 |         //    uart-0 = &uart0;
  17 |         can = &twai;
  18 |         fan-pin = &fan0;
  19 |         fan-pwm = &fan_pwm0;
  20 |         fan-tacho = &fan_tacho0;
  21 |         main-valve-pin = &main_valve0;
  22 |         purge-valve-pin = &purge_valve0;
  23 |         adc-1 = &adc0;
  24 |         can-status-led = &can_led0;
  25 |         counter0 = &counter0;
  26 |         counter1 = &counter1;
  27 |         counter2 = &counter2;
  28 |         counter3 = &counter3;
  29 |         driver-enable = &driver_enable0;
  30 |         driver-pwm = &driver_pwm0;
  31 |         flow-sensor = &flow_meter_0;
  32 |     };
  33 | 
  34 |     chosen {
  35 |         zephyr,sram = &sram1;
  36 |         //        zephyr,console = &uart0;
  37 |         //        zephyr,shell-uart = &uart0;
  38 |         zephyr,console = &usb_serial;
  39 |         zephyr,shell-uart = &usb_serial;
  40 |         zephyr,flash = &flash0;
  41 |         zephyr,code-partition = &slot0_partition;
  42 |         zephyr,bt-hci = &esp32_bt_hci;
  43 |         zephyr,canbus = &twai;
  44 |     };
  45 | 
```

**Co robi ten fragment jako całość:** Składa opis ESP32-S3, partycje Flasha, pinmux oraz wybiera domyślną konsolę i CAN.

- **Linie 1–6 (/dts-v1/ i #include):** Dołącza bazowy `esp32s3.dtsi`, nasz `fccu_v2-pinctrl.dtsi` oraz mapę partycji `partitions_0x0_amp.dtsi` (dającą m.in. `slot0_partition` i `storage_partition` dla NVS).
- **Linie 9–11 (model, compatible):** Nazwa płytki: 'Hydrogreen FCCU-V2 board'.
- **Linie 13–32 (aliases):** Skróty urządzeń: watchdog0 = `&wdt0` (używany w `fccu_watchdog.c`), can = `&twai`, fan-pwm, main-valve-pin, purge-valve-pin, flow-sensor itd.
- **Linie 34–44 (chosen):** Kieruje konsolę i shell na `&usb_serial` (logi prosto po USB-C!), wybiera `&flash0`, `&slot0_partition` oraz magistralę CAN `zephyr,canbus` = `&twai` (używaną w `fccu_can.c`).

#### `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 46–103): Przycisk BOOT, dioda CAN, wyjścia zaworów i wejścia impulsowe

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 46–103)

```dts
  46 |     buttons {
  47 |         compatible = "gpio-keys";
  48 | 
  49 |         button0: button_0 {
  50 |             gpios = <&gpio0 0 (GPIO_PULL_UP | GPIO_ACTIVE_LOW)>;
  51 |             label = "BOOT Button";
  52 |         };
  53 | 
  54 | 
  55 |     };
  56 | 
  57 |     status_leds {
  58 |         compatible = "gpio-leds";
  59 | 
  60 |         can_led0: can_led_0 {
  61 |             gpios = <&gpio0 12 GPIO_ACTIVE_HIGH>; //oryginalny z pliku
  62 |             //            gpios = <&gpio1 16 GPIO_ACTIVE_HIGH>; //esp32s3 super mini
  63 |             label = "CAN status LED";
  64 |         };
  65 |     };
  66 | 
  67 |     gpio_outputs {
  68 |         compatible = "gpio-leds";
  69 | 
  70 |         fan0: fan_0 {
  71 |             gpios = <&gpio1 38 GPIO_ACTIVE_HIGH>;
  72 |             //gpios = <&gpio1 6 GPIO_ACTIVE_HIGH>; /* GPIO38: 38 - 32 = 6 */
  73 |             label = "fan on pin";
  74 |         };
  75 |         main_valve0: main_valve_0 {
  76 |             gpios = <&gpio1 14 GPIO_ACTIVE_HIGH>;
  77 |             label = "main valve on pin";
  78 |         };
  79 |         purge_valve0: purge_valve_0 {
  80 |             gpios = <&gpio1 13 GPIO_ACTIVE_HIGH>;
  81 |             label = "purge valve on pin";
  82 |         };
  83 |         driver_enable0: driver_enable_0 {
  84 |             gpios = <&gpio0 21 GPIO_ACTIVE_HIGH>;
  85 |             label = "driver enable pin";
  86 |         };
  87 |     };
  88 | 
  89 |     gpio_inputs {
  90 |         compatible = "gpio-keys";
  91 | 
  92 |         fan_tacho0: fan_tacho_0 {
  93 |             //gpios = <&gpio1 36 GPIO_ACTIVE_HIGH>; //oryginał
  94 |             gpios = <&gpio1 4 GPIO_ACTIVE_HIGH>; /* GPIO36: 36 - 32 = 4 */
  95 |             label = "fan tacho";
  96 |         };
  97 | 
  98 |         flow_meter_0: flow_meter_0 {
  99 |             gpios = <&gpio0 6 GPIO_ACTIVE_HIGH>; // Pin G6 to GPIO0, nr 6
 100 |             label = "flow meter hz";
 101 |         };
 102 |     };
 103 | 
```

**Co robi ten fragment jako całość:** Cyfrowe wejścia i wyjścia GPIO płytki.

- **Linie 46–55 (button0):** Przycisk BOOT na `GPIO0` (aktywny stanem niskim, pull-up).
- **Linie 57–65 (`can_led0`):** Dioda statusu CAN na `GPIO12` (ACTIVE_HIGH) — używana przez `system_status.c`.
- **Linie 67–87 (`gpio_outputs`):** Wyjścia mocy: `main_valve0` (`&gpio1 14` = `GPIO46`), `purge_valve0` (`&gpio1 13` = `GPIO45`), `driver_enable0` (`GPIO21`), fan0. Używane przez `fccu_actuators.c`.
- **Linie 89–102 (`gpio_inputs`):** Wejścia: `fan_tacho0` (`&gpio1 4` = `GPIO36`) oraz `flow_meter_0` (`&gpio0 6` = `GPIO6` — przerwanie przepływomierza w `fccu_sensors.c`!).

#### `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 104–126): Węzeł zephyr,user (8 kanałów ADC + przyciski) i wyjścia PWM

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 104–126)

```dts
 104 |     zephyr,user {
 105 |         /* ADC1: CH6=GPIO7(LP), CH7=GPIO8(FC_V), CH8=GPIO9(SC_V), CH9=GPIO10(TEMP) */
 106 |         /* ADS1015: CH0=FC_C, CH1=FC_1V, CH2=LP_1, CH3=HP */
 107 |         io-channels = <&adc0 6>, <&adc0 7>, <&adc0 8>, <&adc0 9>,
 108 |                       <&ads1015_48 0>, <&ads1015_48 1>, <&ads1015_48 2>, <&ads1015_48 3>;
 109 |         io-channel-names = "lp_pressure", "fc_voltage", "sc_voltage", "temp_sensor",
 110 |                            "fc_current", "fc_first_cell_voltage", "lp_1_pressure", "hp_pressure";
 111 |         button-onboard-gpios  = <&gpio0 1  (GPIO_ACTIVE_LOW | GPIO_PULL_UP)>;
 112 |         button-external-gpios = <&gpio0 11 (GPIO_ACTIVE_LOW | GPIO_PULL_UP)>;
 113 |     };
 114 | 
 115 |     pwm_leds {
 116 |         compatible = "pwm-leds";
 117 | 
 118 |         fan_pwm0: fan_pwm_0 {
 119 |             pwms = <&ledc0 0 40000 0>;
 120 |         };
 121 |         driver_pwm0: driver_pwm_0 {
 122 |             pwms = <&ledc0 1 40000 0>;
 123 |         };
 124 |     };
 125 | };
 126 | 
```

**Co robi ten fragment jako całość:** Mapuje nazwy czujników analogowych, przyciski użytkownika oraz kanał PWM wentylatora.

- **Linie 104–110 (io-channels / io-channel-names):** 4 kanały wewnętrznego `&adc0` (CH6=`lp_pressure`/`GPIO7`, CH7=`fc_voltage`/`GPIO8`, CH8=`sc_voltage`/`GPIO9`, CH9=`temp_sensor`/`GPIO10`) + 4 kanały `&ads1015_48` (`fc_current`, `fc_first_cell_voltage`, `lp_1_pressure`, `hp_pressure`).
- **Linie 111–112 (button-onboard-gpios / external):** Przycisk na płytce na `GPIO1` (używany przez `fccu_button.c`!) i złącze zewnętrznego przycisku na `GPIO11`.
- **Linie 115–125 (`pwm_leds`: `fan_pwm0`, `driver_pwm0`):** Kanał PWM wentylatora: `&ledc0` kanał 0 (`GPIO37`), okres 40000 ns (= 25 kHz — cicha praca bez piszczenia cewki!), flagi 0.

#### `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 127–219): Flash 8 MB, USB, GPIO, I2C0 (BME280 + ADS1015), wyłączone magistrale i CAN 500 kbps

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 127–219)

```dts
 127 | &flash0 {
 128 |     reg = <0x0 DT_SIZE_M(8)>;
 129 |     ranges = <0x0 0x0 DT_SIZE_M(8)>;
 130 | };
 131 | 
 132 | &usb_serial {
 133 |     status = "okay";
 134 | };
 135 | 
 136 | &uart0 {
 137 |     status = "okay";
 138 |     current-speed = <115200>;
 139 |     pinctrl-0 = <&uart0_default>;
 140 |     pinctrl-names = "default";
 141 | };
 142 | 
 143 | &gpio0 {
 144 |     status = "okay";
 145 | };
 146 | 
 147 | &gpio1 {
 148 |     status = "okay";
 149 | };
 150 | 
 151 | &i2c0 {
 152 |     clock-frequency = <I2C_BITRATE_STANDARD>;
 153 |     pinctrl-0 = <&i2c0_default>;
 154 |     pinctrl-names = "default";
 155 |     status = "okay";
 156 | 
 157 |     bme280_76: bme280@76 {
 158 |         compatible = "bosch,bme280";
 159 |         reg = <0x76>;
 160 |         status = "okay";
 161 |     };
 162 | 
 163 |     bme280_77: bme280@77 {
 164 |         compatible = "bosch,bme280";
 165 |         reg = <0x77>;
 166 |         status = "okay";
 167 |     };
 168 | 
 169 |     ads1015_48: ads1015@48 {
 170 |         compatible = "ti,ads1015";
 171 |         reg = <0x48>;
 172 |         label = "ADS1015_48";
 173 |         #io-channel-cells = <1>;
 174 |         #address-cells = <1>;
 175 |         #size-cells = <0>;
 176 |         status = "okay";
 177 |     };
 178 | 
 179 |     ads1015_49: ads1015@49 {
 180 |         compatible = "ti,ads1015";
 181 |         reg = <0x49>;
 182 |         label = "ADS1015_49";
 183 |         #io-channel-cells = <1>;
 184 |         #address-cells = <1>;
 185 |         #size-cells = <0>;
 186 |         status = "disabled";
 187 |     };
 188 | };
 189 | 
 190 | &i2c1 {
 191 |     clock-frequency = <I2C_BITRATE_STANDARD>;
 192 |     pinctrl-0 = <&i2c1_default>;
 193 |     pinctrl-names = "default";
 194 |     status = "disabled";
 195 | };
 196 | 
 197 | &i2s0 {
 198 |     pinctrl-0 = <&i2s0_default>;
 199 |     pinctrl-names = "default";
 200 |     status = "disabled";
 201 | };
 202 | 
 203 | &i2s1 {
 204 |     pinctrl-0 = <&i2s1_default>;
 205 |     pinctrl-names = "default";
 206 |     status = "disabled";
 207 | };
 208 | 
 209 | &spi2 {
 210 |     status = "disabled";
 211 | };
 212 | 
 213 | &twai {
 214 |     pinctrl-0 = <&twai_default>;
 215 |     pinctrl-names = "default";
 216 |     bitrate = <500000>;
 217 |     status = "okay";
 218 | };
 219 | 
```

**Co robi ten fragment jako całość:** Włącza aktywne peryferia procesora i wyłącza nieużywane.

- **Linie 127–149 (`&flash0`, `&usb_serial`, `&uart0`, `&gpio0`, `&gpio1`):** Deklaruje 8 MB pamięci Flash i włącza port USB-Serial, `UART0` oraz oba banki GPIO.
- **Linie 151–188 (`&i2c0`):** Włącza `I2C0` (100 kHz) oraz układy: `bme280@76` i `bme280@77` (autowykrywanie adresu w `fccu_sensors.c`!), aktywny `ads1015@48` i wyłączony `ads1015@49`.
- **Linie 190–211 (`&i2c1`, `&i2s0`, `&i2s1`, `&spi2`):** Wyłączone (`status = "disabled"`).
- **Linie 213–218 (`&twai`):** Włącza kontroler CAN z prędkością bitrate = 500000 (500 kbps) na pinach `twai_default`.

#### `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 220–325): Timery, Watchdog, ADC0 (12-bit, dzielnik 1/4) i LEDC0

**Kod źródłowy:** `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (linie 220–325)

```dts
 220 | &timer0 {
 221 |     status = "okay";
 222 |     counter0: counter {
 223 |         status = "okay";
 224 |     };
 225 | };
 226 | 
 227 | &timer1 {
 228 |     status = "okay";
 229 |     counter1: counter {
 230 |         status = "okay";
 231 |     };
 232 | };
 233 | 
 234 | &timer2 {
 235 |     status = "okay";
 236 |     counter2: counter {
 237 |         status = "okay";
 238 |     };
 239 | };
 240 | 
 241 | &timer3 {
 242 |     status = "okay";
 243 |     counter3: counter {
 244 |         status = "okay";
 245 |     };
 246 | };
 247 | 
 248 | &wdt0 {
 249 |     status = "okay";
 250 | };
 251 | 
 252 | &trng0 {
 253 |     status = "okay";
 254 | };
 255 | 
 256 | &esp32_bt_hci {
 257 |     status = "okay";
 258 | };
 259 | 
 260 | &wifi {
 261 |     status = "okay";
 262 | };
 263 | 
 264 | &adc0 {
 265 |     status = "okay";
 266 |     unit = <1>;
 267 |     #io-channel-cells = <1>;
 268 |     #address-cells = <1>;
 269 |     #size-cells = <0>;
 270 |     channel-count = <10>;
 271 | 
 272 |     channel@0 {
 273 |         reg = <0>;
 274 |         zephyr,gain = "ADC_GAIN_1_4";
 275 |         zephyr,reference = "ADC_REF_INTERNAL";
 276 |         zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
 277 |         zephyr,resolution = <12>;
 278 |     };
 279 | 
 280 |     channel@6 {
 281 |         reg = <6>;
 282 |         zephyr,gain = "ADC_GAIN_1_4";
 283 |         zephyr,reference = "ADC_REF_INTERNAL";
 284 |         zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
 285 |         zephyr,resolution = <12>;
 286 |     };
 287 |     channel@7 {
 288 |         reg = <7>;
 289 |         zephyr,gain = "ADC_GAIN_1_4";
 290 |         zephyr,reference = "ADC_REF_INTERNAL";
 291 |         zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
 292 |         zephyr,resolution = <12>;
 293 |     };
 294 |     channel@8 {
 295 |         reg = <8>;
 296 |         zephyr,gain = "ADC_GAIN_1_4";
 297 |         zephyr,reference = "ADC_REF_INTERNAL";
 298 |         zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
 299 |         zephyr,resolution = <12>;
 300 |     };
 301 |     channel@9 {
 302 |         reg = <9>;
 303 |         zephyr,gain = "ADC_GAIN_1_4";
 304 |         zephyr,reference = "ADC_REF_INTERNAL";
 305 |         zephyr,acquisition-time = <ADC_ACQ_TIME_DEFAULT>;
 306 |         zephyr,resolution = <12>;
 307 |     };
 308 | };
 309 | 
 310 | &ledc0 {
 311 |     status = "okay";
 312 |     pinctrl-0 = <&ledc0_default>;
 313 |     pinctrl-names = "default";
 314 |     #address-cells = <1>;
 315 |     #size-cells = <0>;
 316 | 
 317 |     channel@0 {
 318 |         reg = <0x0>;
 319 |         timer = <0>;
 320 |     };
 321 |     channel@1 {
 322 |         reg = <0x1>;
 323 |         timer = <1>;
 324 |     };
 325 | };
```

**Co robi ten fragment jako całość:** Konfiguruje timery, watchdog, kanały pomiarowe ADC oraz kanały PWM.

- **Linie 220–262 (`&timer0`..3, `&wdt0`, `&trng0`, bt, wifi):** Włącza timery sprzętowe, watchdog `&wdt0` i moduły bazowe SoC.
- **Linie 264–308 (`&adc0`):** Konfiguruje wewnętrzny ADC1 (12-bit, wewnętrzne napięcie odniesienia, tłumienie `ADC_GAIN_1_4` dające zakres do ~3,1 V) dla kanałów 0, 6, 7, 8 oraz 9 (termistor NTC na `GPIO10`!).
- **Linie 310–325 (`&ledc0`):** Włącza generator PWM LEDC0 i wiąże kanał 0 z timerem 0 (wentylator) oraz kanał 1 z timerem 1.

---

## Część IV. Konfiguracja, zdarzenia i start programu (3 pliki — linijka po linijce)

W tej części poznasz trzy centralne pliki leżące bezpośrednio w folderze `src/`: tablicę wszystkich nastaw (`fccu_config.h`), słownik zdarzeń z atomową siatką bezpieczeństwa (`fccu_events.h`) oraz punkt startowy programu (`main.c`).

---

### Plik `src/fccu_config.h` — Centralna tablica wszystkich stałych, progów i przełączników (87 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/fccu_config.h`
>
> - **Po co ten plik istnieje:** Zbiera w jednym pliku wszystkie parametry czasowe, zabezpieczenia, dzielniki napięcia, parametry termistora NTC i przełączniki funkcji.
> - **Dlaczego napisano go właśnie tak:** Dzięki stałym `#define` żadna liczba nie jest wpisana na ślepo w 15 plikach `.c`, a zarówno firmware, jak i testy ztest korzystają dokładnie z tych samych wartości.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Prawie wszystkie pliki projektu dołączają `fccu_config.h` — jego brak natychmiast zatrzymuje kompilację.

#### `src/fccu_config.h` (linie 1–12): Strażnik nagłówka i parametry zaworu przedmuchowego (Purge)

**Kod źródłowy:** `src/fccu_config.h` (linie 1–12)

```c
   1 | #ifndef INZYNIERKA_FCCU_CONFIG_H
   2 | #define INZYNIERKA_FCCU_CONFIG_H
   3 | 
   4 | /* --- ZAWÓR PURGE (Anti-Idiot & domyślne wartości) --- */
   5 | #define FCCU_PURGE_DURATION_DEFAULT_MS          100U
   6 | #define FCCU_PURGE_DURATION_MIN_MS              10U
   7 | #define FCCU_PURGE_DURATION_MAX_MS              500U
   8 | #define FCCU_PURGE_VOLTAGE_DEFAULT_MV           20000U /* Domyślny próg: 20.0 V */
   9 | #define FCCU_PURGE_VOLTAGE_MIN_VALID_MV         5000   /* Poniżej 5.0 V ogniwo uznajemy za wyłączone (brak fałszywych purge) */
  10 | #define FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S   5U     /* Min. odstęp między przedmuchami od napięcia [s] */
  11 | #define FCCU_MCU_VOLTAGE_TIMEOUT_MS             2000U  /* Maks. wiek ramki 0x104 z MCU [ms] */
  12 | 
```

**Co robi ten fragment jako całość:** Ustala granice bezpieczeństwa czasu otwarcia purge (Anti-Idiot 10–500 ms) oraz progi przedmuchu od napięcia.

- **Linie 1–2 (`#ifndef` / `#define`):** Strażnik nagłówka chroniący przed wielokrotnym wklejeniem pliku.
- **Linia 5 (`FCCU_PURGE_DURATION_DEFAULT_MS` = `100U`):** Domyślny czas otwarcia zaworu purge: 100 ms (0,1 s).
- **Linie 6–7 (MIN = `10U`, MAX = `500U`):** Twardy bezpiecznik: czas otwarcia spoza przedziału 10–500 ms zostanie odrzucony przez `fccu_valves.c`, żeby nikt nie wypuścił przypadkiem całej butli wodoru.
- **Linia 8 (`FCCU_PURGE_VOLTAGE_DEFAULT_MV` = `20000U`):** Domyślny próg napięciowy auto-purge: 20,0 V (20 000 mV).
- **Linia 9 (`FCCU_PURGE_VOLTAGE_MIN_VALID_MV` = 5000):** Poniżej 5,0 V uznajemy, że ogniwo jest wyłączone — blokuje fałszywe przedmuchy na postoju.
- **Linia 10 (`FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S` = `5U`):** Minimalna przerwa 5 sekund między kolejnymi przedmuchami od spadku napięcia.
- **Linia 11 (`FCCU_MCU_VOLTAGE_TIMEOUT_MS` = `2000U`):** Jeśli ramka `0x104` z MCU ma więcej niż 2 sekundy, napięcie uznajemy za nieaktualne.

#### `src/fccu_config.h` (linie 13–32): Progi wentylatora, przepływomierz H2 i okresy pętli głównej

**Kod źródłowy:** `src/fccu_config.h` (linie 13–32)

```c
  13 | /* --- CHŁODZENIE (Wentylator: Histereza & PID) --- */
  14 | #define FCCU_FAN_DUTY_MIN_PCT           0U
  15 | #define FCCU_FAN_DUTY_MAX_PCT           100U
  16 | #define FCCU_FAN_LINEAR_ON_TEMP_C       35U
  17 | #define FCCU_FAN_LINEAR_OFF_TEMP_C      30U
  18 | #define FCCU_FAN_PID_SETPOINT_C         30
  19 | 
  20 | /* --- PRZEPŁYWOMIERZ --- */
  21 | #define FCCU_FLOW_K_FACTOR              1000U /* Impulsy na 1 Ln (1 impuls = 0.001 Ln) */
  22 | #define FCCU_FLOW_SCALE_X100            6000U /* (60 s/min * 100 dla skali 0.01) */
  23 | #define FCCU_FLOW_DEBOUNCE_US           1000U /* 1 ms -> maks. 1000 Hz (60 Ln/min) */
  24 | #define FCCU_FLOW_TIMEOUT_MS            1500U /* Po 1.5 s bez impulsu przepływ = 0 */
  25 | #define FCCU_FLOW_FAST_PERIOD_MS        10U   /* 10 ms = 100 Hz (ramka 0x507) */
  26 | 
  27 | /* --- OKRESY PĘTLI GŁÓWNEJ --- */
  28 | #define FCCU_STATE_TX_PERIOD_MS         10U   /* 10 ms = 100 Hz (ramka 0x500) */
  29 | #define FCCU_FAN_STEP_PERIOD_MS         50U   /* 50 ms = 20 Hz (regulator wentylatora) */
  30 | #define FCCU_TEMP_READ_PERIOD_MS        100U  /* 100 ms = 10 Hz (pomiar NTC) */
  31 | #define FCCU_SLOW_TELEMETRY_PERIOD_MS   1000U /* 1000 ms = 1 Hz (0x502, 0x503, 0x504, 0x506) */
  32 | 
```

**Co robi ten fragment jako całość:** Ustala progi chłodzenia, stałą K przepływomierza oraz cztery częstotliwości pętli sterowania.

- **Linie 14–15 (MIN_PCT = `0U`, MAX_PCT = `100U`):** Zakres wypełnienia PWM wentylatora 0–100%.
- **Linie 16–18 (LINEAR_ON = `35U`, OFF = `30U`, PID_SETPOINT = 30):** Progi histerezy (włącz przy 35°C, wyłącz przy 30°C) oraz temperatura docelowa 30°C dla regulatora PID.
- **Linie 21–22 (FLOW_K_FACTOR = `1000U`, SCALE_X100 = `6000U`):** 1000 impulsów = 1 normolitr H2 (1 impuls = 0,001 Ln); mnożnik 60 s/min × 100 = 6000.
- **Linie 23–25 (DEBOUNCE = 1000 us, TIMEOUT = 1500 ms, FAST_PERIOD = 10 ms):** Odrzuca szumy szybsze niż 1 ms (maks. 1000 Hz = 60 Ln/min), zeruje przepływ po 1,5 s bez impulsu oraz ustawia 100 Hz (10 ms) dla wątku ramki `0x507`.
- **Linie 28–31 (OKRESY PĘTLI):** 10 ms (100 Hz) dla ramki stanu `0x500`, 50 ms (20 Hz) dla regulatora wentylatora, 100 ms (10 Hz) dla odczytu termistora NTC, 1000 ms (1 Hz) dla wolnych czujników i telemetrii `0x502`/503/504/506.

#### `src/fccu_config.h` (linie 33–70): Bezpieczeństwo Fail-Safe, przycisk, dzielniki napięcia i przełączniki czujników

**Kod źródłowy:** `src/fccu_config.h` (linie 33–70)

```c
  33 | /* --- BEZPIECZEŃSTWO (Fail-Safe) --- */
  34 | /* 1 = zatrzymanie do STATE_STOPPED po 3000 ms bez podtrzymania od mastera */
  35 | #define FCCU_ENABLE_CAN_FAILSAFE        1
  36 | #define FCCU_CAN_TIMEOUT_MS             3000U
  37 | #define FCCU_WDT_TIMEOUT_MS             2000U
  38 | 
  39 | /* --- PRZYCISK --- */
  40 | #define FCCU_BUTTON_DEBOUNCE_MS         25U
  41 | #define FCCU_BUTTON_DOUBLE_CLICK_MS     400U
  42 | 
  43 | /* --- PRZELICZNIKI DZIELNIKÓW NAPIĘCIA (ze schematu FCCU v2) --- */
  44 | /* Dzielnik 10k / 15k -> V_in = V_adc * 5 / 3 */
  45 | #define FCCU_DIV_10K_15K_NUM            5
  46 | #define FCCU_DIV_10K_15K_DEN            3
  47 | 
  48 | /* Dzielnik FC_V / SC_V (R=6k8, RV=2k, R=3k3 -> środek potencjometru: 12.1k / 4.3k)
  49 |  * Po ustawieniu potencjometrów RV5 / RV4 zmierz napięcie multimetrem i skoryguj mianownik. */
  50 | #define FCCU_DIV_FC_V_NUM               121
  51 | #define FCCU_DIV_FC_V_DEN               43
  52 | 
  53 | /* --- PARAMETRY CZUJNIKÓW (uzupełnij z not katalogowych czujników) --- */
  54 | /* Zakresy wejściowe po odtworzeniu napięcia 0..5000 mV -> wartość fizyczna * 100 (skala DBC 0.01) */
  55 | #define FCCU_LP_MV_MIN                  500     /* np. 0.5 V = 0 bar */
  56 | #define FCCU_LP_MV_MAX                  4500    /* np. 4.5 V = max bar */
  57 | #define FCCU_LP_MAX_BAR_X100            1000    /* 10.00 bar (max w DBC) */
  58 | 
  59 | #define FCCU_HP_MV_MIN                  500
  60 | #define FCCU_HP_MV_MAX                  4500
  61 | #define FCCU_HP_MAX_BAR_X100            35000   /* 350.00 bar */
  62 | 
  63 | #define FCCU_FC_C_ZERO_MV               2500    /* np. 2.5 V dla 0 A */
  64 | #define FCCU_FC_C_SENS_MV_PER_A         100     /* np. 100 mV / A */
  65 | 
  66 | #define FCCU_USE_BME280                 1
  67 | 
  68 | /* 0 = tylko flow_meter, fan, main_valve, purge_valve | 1 = pełne ADC + BME280 */
  69 | #define FCCU_USE_EXTRA_SENSORS          0
  70 | 
```

**Co robi ten fragment jako całość:** Ustawia limity awaryjne, czasy przycisku oraz parametry fizyczne czujników ciśnienia i prądu.

- **Linie 35–37 (ENABLE_CAN_FAILSAFE = 1, `CAN_TIMEOUT` = `3000U`, WDT = `2000U`):** Aktywuje awaryjne zatrzymanie po 3000 ms ciszy na CAN oraz 2000 ms limitu sprzętowego watchdoga.
- **Linie 40–41 (BUTTON_DEBOUNCE = `25U`, DOUBLE_CLICK = `400U`):** 25 ms na ustabilizowanie styków przycisku, 400 ms okno na drugie kliknięcie.
- **Linie 45–51 (DIV_10K_15K = 5/3, DIV_FC_V = 121/43):** Współczynniki sprzętowych dzielników rezystorowych z płytki `fccu_v2`.
- **Linie 55–64 (LP, HP, `FC_C`):** Zakresy czujników: LP 0,5–4,5 V → 0..10,00 bar; HP 0,5–4,5 V → 0..350,00 bar; prąd `FC_C`: 2,5 V = 0 A, 100 mV/A.
- **Linie 66–69 (USE_BME280 = 1, USE_EXTRA_SENSORS = 0):** Włącza BME280; dodatkowe 5 kanałów ADC + ramka `0x503` są wyłączone (0) do czasu podpięcia pełnej wiązki czujników.

#### `src/fccu_config.h` (linie 71–87): Tor termistora NTC ogniwa i auto-start maszyny stanów

**Kod źródłowy:** `src/fccu_config.h` (linie 71–87)

```c
  71 | /* --- TERMISTOR OGNIWA (J7 T_R -> IC2 -> GPIO10 / ADC1_CH9) --- */
  72 | #define FCCU_USE_FC_TEMP                1
  73 | #define FCCU_FC_TEMP_TYPE_PT1000        0      /* 0 = NTC 1k, 1 = Pt1000 */
  74 | #define FCCU_FC_TEMP_VCC_MV             3300   /* Zasilanie dzielnika R58 (+3.3V) */
  75 | #define FCCU_FC_TEMP_PULLUP_OHM         10000  /* R58 = 10k */
  76 | #define FCCU_FC_TEMP_OPAMP_GAIN_NUM     11     /* Wzmacniacz IC2 o wzmocnieniu 11x */
  77 | #define FCCU_FC_TEMP_OPAMP_GAIN_DEN     1
  78 | #define FCCU_FC_TEMP_ADC_MAX_MV         3070   /* Górna granica ważnego pomiaru ADC [mV] */
  79 | #define FCCU_FC_TEMP_R25_OHM            1000   /* Rezystancja czujnika w 25 degC (1k) */
  80 | #define FCCU_FC_TEMP_NTC_BETA_K         3950   /* Stała Beta NTC (zmień wg noty termistora) */
  81 | 
  82 | /* --- MASZYNA STANÓW --- */
  83 | /* 1 = start w STATE_INIT i natychmiastowe przejście do STATE_RUNNING (bez stacyjki)
  84 |  * 0 = oczekiwanie w STATE_INIT na sygnał stacyjki / ramkę CAN 0x510=1 */
  85 | #define FCCU_AUTO_START_FROM_INIT       1
  86 | 
  87 | #endif //INZYNIERKA_FCCU_CONFIG_H
```

**Co robi ten fragment jako całość:** Parametry obwodu pomiaru temperatury na `GPIO10` oraz tryb startu płytki.

- **Linie 72–73 (USE_FC_TEMP = 1, TYPE_PT1000 = 0):** Włącza pomiar temperatury ogniwa termistorem NTC 1 kΩ (zmień TYPE_PT1000 na 1 dla czujnika Pt1000).
- **Linie 74–80 (VCC = 3300, PULLUP = 10000, GAIN = 11/1, `ADC_MAX` = 3070, R25 = 1000, BETA = 3950):** Parametry toru pomiarowego J7 → R58 (10k) → wzmacniacz IC2 (11x) → `GPIO10`. Napięcie >= 3070 mV oznacza awarię/odpięty czujnik.
- **Linia 85 (`FCCU_AUTO_START_FROM_INIT` = 1):** 1 = po włączeniu zasilania sam przechodzi INIT → RUNNING; 0 = czeka na CAN `0x510` = 1.
- **Linia 87 (`#endif`):** Koniec strażnika nagłówka.

---

### Plik `src/fccu_events.h` — Słownik 9 zdarzeń, kolejka fccu_event_q i atomowa siatka bezpieczeństwa (71 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/fccu_events.h`
>
> - **Po co ten plik istnieje:** Definiuje format zdarzeń (`fccu_event_t`), udostępnia kolejkę oraz realizuje bezpieczne wrzucanie zdarzeń (`fccu_event_post`) z zapasowymi bitami atomowymi na wypadek przepełnienia kolejki.
> - **Dlaczego napisano go właśnie tak:** Gdyby burza ramek CAN zapełniła wszystkie 16 miejsc w kolejce, rozkaz STOP oraz zamknięcie zaworu purge nigdy nie zaginą — zapalą bity w `fccu_crit_flags`.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Żaden moduł (CAN, przycisk, timer purge) nie mógłby przekazywać zdarzeń do głównej pętli.

#### `src/fccu_events.h` (linie 1–23): Nagłówki, numery 2 bitów krytycznych i lista 9 typów zdarzeń

**Kod źródłowy:** `src/fccu_events.h` (linie 1–23)

```c
   1 | #ifndef INZYNIERKA_FCCU_EVENTS_H
   2 | #define INZYNIERKA_FCCU_EVENTS_H
   3 | 
   4 | #include <errno.h>
   5 | #include <stdint.h>
   6 | #include <zephyr/kernel.h>
   7 | #include <zephyr/sys/atomic.h>
   8 | 
   9 | #define FCCU_CRIT_STOP_BIT       0
  10 | #define FCCU_CRIT_PURGE_DONE_BIT 1
  11 | 
  12 | typedef enum {
  13 |     FCCU_EVT_CAN_SYSTEM_ENABLE,
  14 |     FCCU_EVT_CAN_MAIN_VALVE,
  15 |     FCCU_EVT_CAN_MANUAL_PURGE,
  16 |     FCCU_EVT_CAN_FAN_CMD,
  17 |     FCCU_EVT_CAN_FAN_SETTINGS,
  18 |     FCCU_EVT_CAN_VALVE_SETTINGS,
  19 |     FCCU_EVT_BTN_SINGLE_CLICK,
  20 |     FCCU_EVT_BTN_DOUBLE_CLICK,
  21 |     FCCU_EVT_PURGE_TIMEOUT
  22 | } fccu_event_type_t;
  23 | 
```

**Co robi ten fragment jako całość:** Wprowadza typy Zephyra i nazywa wszystkie zdarzenia obsługiwane przez sterownik.

- **Linie 4–7 (#include ...):** Kody błędów (`-EINVAL`), typy liczb, kolejki `k_msgq` i atomowe flagi `atomic_t`.
- **Linie 9–10 (`FCCU_CRIT_STOP_BIT` = 0, `FCCU_CRIT_PURGE_DONE_BIT` = 1):** Dwa bity bezpieczeństwa w zmiennej `fccu_crit_flags`.
- **Linie 12–22 (`fccu_event_type_t`):** 6 zdarzeń z CAN (`0x510`, `0x511`, `0x512`, `0x513`, `0x520`, `0x521`), 2 z przycisku (single/double click) i 1 z timera (koniec czasu otwarcia purge).

#### `src/fccu_events.h` (linie 24–49): Struktura pojedynczego zdarzenia fccu_event_t z unią data

**Kod źródłowy:** `src/fccu_events.h` (linie 24–49)

```c
  24 | typedef struct {
  25 |     fccu_event_type_t type;
  26 |     uint32_t          timestamp_ms;
  27 |     union {
  28 |         uint8_t u8_val;
  29 |         struct {
  30 |             uint8_t on;
  31 |             uint8_t duty;
  32 |         } fan_cmd;
  33 |         struct {
  34 |             uint8_t  mode;
  35 |             uint16_t p_gain;
  36 |             uint16_t i_gain;
  37 |             uint16_t d_gain;
  38 |         } fan_settings;
  39 |         struct {
  40 |             uint16_t interval_s;
  41 |             uint16_t duration_ms;
  42 |             uint8_t  has_voltage_cfg;
  43 |             uint8_t  mode;
  44 |             uint16_t voltage_threshold_mv;
  45 |             uint8_t  voltage_cooldown_s;
  46 |         } valve_settings;
  47 |     } data;
  48 | } fccu_event_t;
  49 | 
```

**Co robi ten fragment jako całość:** Kształt „karteczki” wkładanej do kolejki: typ, znacznik czasu oraz ładunek danych.

- **Linie 25–26 (type, `timestamp_ms`):** Typ komunikatu i dokładna milisekunda jego powstania.
- **Linie 27–47 (`union` data):** Wspólna przestrzeń pamięci oszczędzająca RAM: `u8_val` (0/1), `fan_cmd` (on/duty), `fan_settings` (mode/P/I/D) albo `valve_settings` (interwał/czas/flaga `has_voltage_cfg`/tryb/próg mV/cooldown).

#### `src/fccu_events.h` (linie 50–71): Deklaracje extern i funkcja fccu_event_post()

**Kod źródłowy:** `src/fccu_events.h` (linie 50–71)

```c
  50 | /* Globalna kolejka zdarzeń oraz flagi krytyczne zdefiniowane w main.c */
  51 | extern struct k_msgq fccu_event_q;
  52 | extern atomic_t      fccu_crit_flags;
  53 | 
  54 | static inline int fccu_event_post(const fccu_event_t *evt) {
  55 |     if (evt == NULL) {
  56 |         return -EINVAL;
  57 |     }
  58 | 
  59 |     /* K_NO_WAIT pozwala bezpiecznie wołać tę funkcję także z ISR */
  60 |     int ret = k_msgq_put(&fccu_event_q, evt, K_NO_WAIT);
  61 |     if (ret != 0) {
  62 |         if (evt->type == FCCU_EVT_CAN_SYSTEM_ENABLE && evt->data.u8_val == 0U) {
  63 |             atomic_set_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT);
  64 |         } else if (evt->type == FCCU_EVT_PURGE_TIMEOUT) {
  65 |             atomic_set_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT);
  66 |         }
  67 |     }
  68 |     return ret;
  69 | }
  70 | 
  71 | #endif //INZYNIERKA_FCCU_EVENTS_H
```

**Co robi ten fragment jako całość:** Bezpieczny nadawca zdarzeń działający zarówno z wątków, jak i z przerwań ISR.

- **Linie 51–52 (`extern` `fccu_event_q`, `fccu_crit_flags`):** Wskazują globalne obiekty zdefiniowane w `main.c` (lub w `test_fccu_events.c` podczas testów).
- **Linie 54–57 (ochrona `NULL`):** Jeśli evt == `NULL`, zwraca `-EINVAL` bez ryzyka awarii.
- **Linia 60 (`k_msgq_put(..., K_NO_WAIT)`):** Wrzuca zdarzenie bez czekania (obowiązkowe w przerwaniach ISR!).
- **Linie 61–67 (obsługa przepełnienia kolejki):** Jeśli kolejka jest pełna (ret != 0): dla STOP (SYSTEM_ENABLE z `u8_val` == `0U`) ustawia `FCCU_CRIT_STOP_BIT`; dla `PURGE_TIMEOUT` ustawia `FCCU_CRIT_PURGE_DONE_BIT`. Zwykłe zdarzenia (np. START lub przycisk) nie zapalają flag.
- **Linia 68 (`return` ret):** Zwraca 0 przy sukcesie lub ujemny kod błędu.

---

### Plik `src/main.c` — Punkt startowy programu, definicja kolejki, wątek 100 Hz i spięcie ze sprzętem (113 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/main.c`
>
> - **Po co ten plik istnieje:** Tworzy kolejkę zdarzeń, podpina prawdziwe sterowniki ESP32-S3 do tablicy `board_hal`, uruchamia osobny wątek szybkiego przepływu `0x507` (100 Hz) oraz kręci główną pętlą czasu rzeczywistego.
> - **Dlaczego napisano go właśnie tak:** Jest maksymalnie odchudzony (113 linii) — całą logikę przejął przetestowany w QEMU moduł `src/core/fccu_controller.c.`
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Linker nie zbuduje programu bez funkcji `main()`.

#### `src/main.c` (linie 1–26): Nagłówki, logowanie, kolejka fccu_event_q i instancja ctrl

**Kod źródłowy:** `src/main.c` (linie 1–26)

```c
   1 | #include <zephyr/kernel.h>
   2 | #include <zephyr/sys/atomic.h>
   3 | #include <zephyr/logging/log.h>
   4 | 
   5 | #include "fccu_config.h"
   6 | #include "fccu_events.h"
   7 | 
   8 | #include "core/fccu_controller.h"
   9 | #include "core/fccu_flow.h"
  10 | 
  11 | #include "bsp/fccu_actuators.h"
  12 | #include "bsp/fccu_button.h"
  13 | #include "bsp/fccu_sensors.h"
  14 | #include "bsp/fccu_watchdog.h"
  15 | #include "bsp/system_status.h"
  16 | #include "bsp/fccu_storage.h"
  17 | 
  18 | #include "comm/fccu_can.h"
  19 | 
  20 | LOG_MODULE_REGISTER(fccu_main, LOG_LEVEL_INF);
  21 | 
  22 | K_MSGQ_DEFINE(fccu_event_q, sizeof(fccu_event_t), 16, 4);
  23 | atomic_t fccu_crit_flags = ATOMIC_INIT(0);
  24 | 
  25 | static fccu_controller_t ctrl;
  26 | 
```

**Co robi ten fragment jako całość:** Podłącza wszystkie moduły i rezerwuje pamięć globalną aplikacji.

- **Linie 1–18 (#include ...):** Nagłówki Zephyra, konfiguracja, zdarzenia, warstwa core, bsp oraz comm.
- **Linia 20 (`LOG_MODULE_REGISTER(fccu_main, LOG_LEVEL_INF)`):** Rejestruje logi modułu głównego.
- **Linie 22–23 (`K_MSGQ_DEFINE` + `fccu_crit_flags`):** Definiuje 16-elementową kolejkę zdarzeń (wyrównanie 4 B) i atomową maskę flag krytycznych.
- **Linia 25 (`static` `fccu_controller_t` ctrl):** Prywatna główna instancja sterownika FCCU.

#### `src/main.c` (linie 27–43): Tablica board_hal (14 prawdziwych funkcji sprzętowych)

**Kod źródłowy:** `src/main.c` (linie 27–43)

```c
  27 | static const fccu_controller_hal_t board_hal = {
  28 |         .set_main_valve            = fccu_actuators_set_main_valve,
  29 |         .set_purge_valve           = fccu_actuators_set_purge_valve,
  30 |         .schedule_purge_close      = fccu_actuators_schedule_purge_close,
  31 |         .set_fan_duty              = fccu_actuators_set_fan_duty,
  32 |         .emergency_stop            = fccu_actuators_emergency_stop,
  33 |         .can_send_state            = fccu_can_send_state,
  34 |         .can_send_telemetry        = fccu_can_send_telemetry,
  35 |         .can_get_mcu_fc_voltage_mv = fccu_can_get_mcu_fc_voltage_mv,
  36 |         .sensors_read_all          = fccu_sensors_read_all,
  37 |         .sensors_read_temp         = fccu_sensors_read_temp,
  38 |         .sensors_read_slow         = fccu_sensors_read_slow,
  39 |         .sensors_get_flow_snapshot = fccu_sensors_get_flow_snapshot,
  40 |         .storage_load              = fccu_storage_load,
  41 |         .storage_save              = fccu_storage_save
  42 | };
  43 | 
```

**Co robi ten fragment jako całość:** Wypełnia interfejs HAL adresami funkcji ze sterowników ESP32-S3 (słowo `const` umieszcza tablicę w Flashu).

- **Linie 28–32 (aktuatory):** Zawór główny, purge, timer zamknięcia purge, PWM wentylatora, `emergency_stop`.
- **Linie 33–35 (CAN):** Wysyłka `0x500`, telemetrii oraz odczyt napięcia MCU `0x104`.
- **Linie 36–39 (czujniki):** Odczyt wszystkich czujników, szybkiego NTC, wolnych czujników i migawki przepływomierza.
- **Linie 40–41 (Flash NVS):** Odczyt i zapis ustawień z pamięci trwałej.

#### `src/main.c` (linie 44–69): Równoległy wątek szybkiego przepływu 100 Hz (flow_fast_thread_fn)

**Kod źródłowy:** `src/main.c` (linie 44–69)

```c
  44 | static void flow_fast_thread_fn(void *p1, void *p2, void *p3) {
  45 |     ARG_UNUSED(p1);
  46 |     ARG_UNUSED(p2);
  47 |     ARG_UNUSED(p3);
  48 | 
  49 |     int64_t next_tick_ms = k_uptime_get();
  50 | 
  51 |     while (1) {
  52 |         fccu_flow_snapshot_t snap;
  53 |         fccu_sensors_get_flow_snapshot(&snap);
  54 |         uint32_t flow_x1000 = fccu_flow_calc_x1000_from_period_us(snap.effective_period_us);
  55 |         fccu_can_send_flow_fast(flow_x1000);
  56 | 
  57 |         next_tick_ms += FCCU_FLOW_FAST_PERIOD_MS;
  58 |         int64_t rem_ms = next_tick_ms - k_uptime_get();
  59 |         if (rem_ms > 0) {
  60 |             k_sleep(K_MSEC((uint32_t)rem_ms));
  61 |         } else {
  62 |             next_tick_ms = k_uptime_get();
  63 |             k_yield();
  64 |         }
  65 |     }
  66 | }
  67 | 
  68 | K_THREAD_DEFINE(flow_fast_tid, 1024, flow_fast_thread_fn, NULL, NULL, NULL, 6, 0, 100);
  69 | 
```

**Co robi ten fragment jako całość:** Wysyła ramkę CAN `0x507` co dokładnie 10 ms niezależnie od wolniejszych operacji w `main()`.

- **Linie 44–49 (sygnatura + `next_tick_ms`):** Wycisza nieużywane parametry wątku (ARG_UNUSED) i zapamiętuje 64-bitowy czas startowy.
- **Linie 51–55 (odczyt i wysyłka `0x507`):** Pobiera atomową migawkę okresu impulsów, przelicza na [0,001 Ln/min] i wysyła ramkę `0x507` bez blokowania.
- **Linie 57–64 (harmonogram bez dryfu):** Dodaje 10 ms do docelowego czasu `next_tick_ms` i śpi dokładnie tyle, ile brakuje (`rem_ms`). Przy opóźnieniu resynchronizuje zegar i woła `k_yield()`.
- **Linia 68 (`K_THREAD_DEFINE(..., 1024, ..., 6, 0, 100)`):** Stos 1024 B, priorytet 6 (niższy niż main), opóźnienie startu 100 ms (by main zdążył uruchomić CAN).

#### `src/main.c` (linie 70–93): main() — inicjalizacja sprzętu, odczyt Flash i rozruch

**Kod źródłowy:** `src/main.c` (linie 70–93)

```c
  70 | int main(void) {
  71 |     init_system_status();
  72 |     fccu_controller_init(&ctrl, &board_hal);
  73 | 
  74 |     if (fccu_actuators_init() != 0 ||
  75 |         fccu_button_init() != 0 ||
  76 |         fccu_sensors_init() != 0 ||
  77 |         fccu_can_init() != 0 ||
  78 |         fccu_watchdog_init() != 0) {
  79 |         LOG_ERR("Hardware init failed! Entering safe halt.");
  80 |         fccu_actuators_emergency_stop();
  81 |         return -1;
  82 |     }
  83 | 
  84 |     if (fccu_storage_init() == 0) {
  85 |         (void)fccu_controller_load_settings(&ctrl);
  86 |     }
  87 | 
  88 |     uint32_t boot_ms = k_uptime_get_32();
  89 |     fccu_controller_start(&ctrl, boot_ms);
  90 | 
  91 |     LOG_INF("FCCU started in state=%u (fan duty=%u%%)",
  92 |             (unsigned int)ctrl.state_ctx.state, ctrl.fan_ctx.duty);
  93 | 
```

**Co robi ten fragment jako całość:** Sprawdza gotowość wszystkich układów i przygotowuje sterownik do pracy.

- **Linie 71–72 (`init_system_status` + `controller_init`):** Startuje diodę statusu LED i inicjalizuje kontroler z tablicą `board_hal`.
- **Linie 74–82 (bezpiecznik inicjalizacji sprzętu):** Awaria dowolnego z 5 podzespołów (aktuatory, przycisk, czujniki, CAN, watchdog) natychmiast wywołuje `emergency_stop()` i kończy program kodem -1.
- **Linie 84–86 (Flash NVS — opcjonalny przy rozruchu):** Jeśli Flash się zamontował, wczytuje zapisane ustawienia. Brak Flasha nie blokuje jazdy (używane są bezpieczne domyślne nastawy).
- **Linie 88–92 (`fccu_controller_start` + `LOG_INF`):** Wykonuje pierwszy odczyt czujników, ustala stan startowy i melduje gotowość w logu.

#### `src/main.c` (linie 94–113): main() — nieskończona pętla czasu rzeczywistego

**Kod źródłowy:** `src/main.c` (linie 94–113)

```c
  94 |     fccu_event_t evt;
  95 | 
  96 |     while (1) {
  97 |         fccu_watchdog_feed();
  98 | 
  99 |         k_timeout_t wait_timeout = (atomic_get(&fccu_crit_flags) != 0) ? K_NO_WAIT : K_MSEC(5);
 100 |         if (k_msgq_get(&fccu_event_q, &evt, wait_timeout) == 0) {
 101 |             fccu_controller_handle_event(&ctrl, &evt);
 102 |             while (k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT) == 0) {
 103 |                 fccu_controller_handle_event(&ctrl, &evt);
 104 |             }
 105 |         }
 106 | 
 107 |         uint32_t now_ms = k_uptime_get_32();
 108 |         fccu_controller_process_crit_flags(&ctrl, &fccu_crit_flags, now_ms);
 109 |         fccu_controller_tick(&ctrl, now_ms);
 110 |     }
 111 | 
 112 |     return 0;
 113 | }
```

**Co robi ten fragment jako całość:** Karmi watchdoga, opróżnia kolejkę zdarzeń, reaguje na flagi krytyczne i napędza `tick()` sterownika.

- **Linia 97 (`fccu_watchdog_feed()`):** Resetuje 2-sekundowy watchdog w każdym obrocie pętli.
- **Linie 99–105 (odbiór zdarzeń z kolejki):** Gdy aktywna jest flaga krytyczna → `K_NO_WAIT` (reakcja natychmiastowa!); normalnie czeka do 5 ms. Po wyjęciu pierwszego zdarzenia opróżnia od razu całą kolejkę pętlą `while`.
- **Linie 107–109 (`process_crit_flags` + tick):** Przetwarza zapasowe bity STOP/`PURGE_DONE` i wywołuje `fccu_controller_tick(&ctrl, now_ms)`.

---

## Część V. Mózg sterownika — warstwa czystej logiki src/core/ (11 plików — linijka po linijce)

Wszystkie pliki w katalogu `src/core`/ to czysta logika i matematyka — zero dotykania nóżek ESP32, rejestrów ADC czy CAN. Dzięki temu każdy moduł jest przejrzysty i w 100% przetestowany w symulatorze QEMU.

---

### Plik `src/core/fccu_state.h` — Menu maszyny stanów pracy sterownika (25 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_state.h`
>
> - **Po co ten plik istnieje:** Definiuje 4 stany pracy (INIT, STARTING, RUNNING, STOPPED), strukturę pamięci i 5 funkcji przejść oraz failsafe CAN.
> - **Dlaczego napisano go właśnie tak:** Oddzielenie reguł stanów od sprzętu gwarantuje jasne, łatwe do sprawdzenia zasady bezpieczeństwa.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler, moduł CAN i testy stanów nie mogłyby się skompilować.

#### `src/core/fccu_state.h` (linie 1–25): Stany pracy, kontekst fccu_state_ctx_t i 5 funkcji API

**Kod źródłowy:** `src/core/fccu_state.h` (linie 1–25)

```c
   1 | #ifndef INZYNIERKA_FCCU_STATE_H
   2 | #define INZYNIERKA_FCCU_STATE_H
   3 | 
   4 | #include <stdint.h>
   5 | #include <stdbool.h>
   6 | 
   7 | typedef enum {
   8 |     STATE_INIT     = 0,
   9 |     STATE_STARTING = 1,
  10 |     STATE_RUNNING  = 2,
  11 |     STATE_STOPPED  = 3
  12 | } fccu_state_t;
  13 | 
  14 | typedef struct {
  15 |     fccu_state_t state;
  16 |     uint32_t     last_can_rx_ms;
  17 | } fccu_state_ctx_t;
  18 | 
  19 | void         fccu_state_init(fccu_state_ctx_t *ctx);
  20 | void         fccu_state_notify_can_rx(fccu_state_ctx_t *ctx, uint32_t now_ms);
  21 | void         fccu_state_set_enable(fccu_state_ctx_t *ctx, uint8_t cmd_enable, uint32_t now_ms);
  22 | fccu_state_t fccu_state_step(fccu_state_ctx_t *ctx, uint32_t now_ms);
  23 | bool         fccu_state_check_failsafe(fccu_state_ctx_t *ctx, uint32_t now_ms);
  24 | 
  25 | #endif //INZYNIERKA_FCCU_STATE_H
```

**Co robi ten fragment jako całość:** Pełny interfejs maszyny stanów zgodny z wartościami DBC dla ramki `0x500`.

- **Linie 7–12 (`fccu_state_t`):** `STATE_INIT` = 0 (po starcie), `STATE_STARTING` = 1 (rozruch), `STATE_RUNNING` = 2 (praca — wolno otwierać zawory i kręcić wentylatorem), `STATE_STOPPED` = 3 (zatrzymany / awaryjny STOP).
- **Linie 14–17 (`fccu_state_ctx_t`):** Przechowuje bieżący state oraz czas ostatniego kontaktu CAN (`last_can_rx_ms`).
- **Linie 19–23 (5 funkcji):** init, `notify_can_rx` (odświeżenie zegara CAN), `set_enable` (rozkaz 0/1 z `0x510`), step (krok przejścia), `check_failsafe` (limit 3000 ms).

---

### Plik `src/core/fccu_state.c` — Implementacja maszyny stanów i failsafe 3000 ms (62 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_state.c`
>
> - **Po co ten plik istnieje:** Realizuje wszystkie przejścia między stanami i wykrywa utratę łączności CAN z odpornością na przepełnienie `uint32_t`.
> - **Dlaczego napisano go właśnie tak:** Każda funkcja ma strażnika `NULL`, błędne komendy (>1) nie wyłączają pojazdu, a ze stanu STOPPED układ nigdy sam się nie uruchomi.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Program nie zlinkuje się bez logiki przejść stanów.

#### `src/core/fccu_state.c` (linie 1–19): init() i notify_can_rx()

**Kod źródłowy:** `src/core/fccu_state.c` (linie 1–19)

```c
   1 | #include "fccu_state.h"
   2 | #include "fccu_config.h"
   3 | #include <stddef.h>
   4 | 
   5 | void fccu_state_init(fccu_state_ctx_t *ctx) {
   6 |     if (ctx == NULL) {
   7 |         return;
   8 |     }
   9 |     ctx->state = STATE_INIT;
  10 |     ctx->last_can_rx_ms = 0U;
  11 | }
  12 | 
  13 | void fccu_state_notify_can_rx(fccu_state_ctx_t *ctx, uint32_t now_ms) {
  14 |     if (ctx == NULL) {
  15 |         return;
  16 |     }
  17 |     ctx->last_can_rx_ms = now_ms;
  18 | }
  19 | 
```

**Co robi ten fragment jako całość:** Inicjalizacja do `STATE_INIT` oraz odświeżanie czasu kontaktu CAN.

- **Linie 5–11 (`fccu_state_init`):** Chroni przed `NULL`, ustawia `STATE_INIT` i zeruje `last_can_rx_ms`.
- **Linie 13–18 (`fccu_state_notify_can_rx`):** Zapisuje `now_ms` jako chwilę ostatniej odebranej ramki CAN.

#### `src/core/fccu_state.c` (linie 20–51): set_enable() i step()

**Kod źródłowy:** `src/core/fccu_state.c` (linie 20–51)

```c
  20 | void fccu_state_set_enable(fccu_state_ctx_t *ctx, uint8_t cmd_enable, uint32_t now_ms) {
  21 |     if (ctx == NULL) {
  22 |         return;
  23 |     }
  24 |     ctx->last_can_rx_ms = now_ms;
  25 | 
  26 |     if (cmd_enable == 1U && (ctx->state == STATE_INIT || ctx->state == STATE_STOPPED)) {
  27 |         ctx->state = STATE_STARTING;
  28 |     } else if (cmd_enable == 0U) {
  29 |         ctx->state = STATE_STOPPED;
  30 |     }
  31 | }
  32 | 
  33 | fccu_state_t fccu_state_step(fccu_state_ctx_t *ctx, uint32_t now_ms) {
  34 |     if (ctx == NULL) {
  35 |         return STATE_STOPPED;
  36 |     }
  37 | 
  38 | #if FCCU_AUTO_START_FROM_INIT
  39 |     if (ctx->state == STATE_INIT) {
  40 |         ctx->state = STATE_STARTING;
  41 |     }
  42 | #endif
  43 | 
  44 |     if (ctx->state == STATE_STARTING) {
  45 |         ctx->state = STATE_RUNNING;
  46 |         ctx->last_can_rx_ms = now_ms;
  47 |     }
  48 | 
  49 |     return ctx->state;
  50 | }
  51 | 
```

**Co robi ten fragment jako całość:** Obsługuje rozkazy START/STOP oraz automatyczny rozruch z INIT.

- **Linie 20–31 (`fccu_state_set_enable`):** Odświeża czas CAN. Dla cmd==1 w INIT lub STOPPED przechodzi do STARTING; dla cmd==0 z dowolnego stanu przechodzi do STOPPED; błędne wartości (np. 2, 99) są ignorowane.
- **Linie 33–50 (`fccu_state_step`):** Dla `NULL` zwraca bezpieczne `STATE_STOPPED`. Jeśli `FCCU_AUTO_START_FROM_INIT`==1, zamienia INIT → STARTING (ale NIGDY STOPPED → STARTING!). Następnie zamienia STARTING → RUNNING i zapisuje `now_ms` w `last_can_rx_ms`.

#### `src/core/fccu_state.c` (linie 52–62): check_failsafe() — odcięcie po 3000 ms bez CAN

**Kod źródłowy:** `src/core/fccu_state.c` (linie 52–62)

```c
  52 | bool fccu_state_check_failsafe(fccu_state_ctx_t *ctx, uint32_t now_ms) {
  53 |     if (ctx == NULL || ctx->state != STATE_RUNNING) {
  54 |         return false;
  55 |     }
  56 | 
  57 |     if ((now_ms - ctx->last_can_rx_ms) >= FCCU_CAN_TIMEOUT_MS) {
  58 |         ctx->state = STATE_STOPPED;
  59 |         return true;
  60 |     }
  61 |     return false;
  62 | }
```

**Co robi ten fragment jako całość:** Pilnuje aktywnej łączności podczas pracy w `STATE_RUNNING`.

- **Linie 52–55 (strażnik):** Działa tylko w `STATE_RUNNING` (w pozostałych stanach zwraca `false`).
- **Linie 57–61 (odejmowanie bez znaku):** Jeśli (`now_ms` - `last_can_rx_ms`) >= `3000U` → wymusza `STATE_STOPPED` i zwraca `true`. Odporne na przekręcenie `uint32_t` po 49,7 dniach!

---

### Plik `src/core/fccu_valves.h` — Menu logiki zaworu głównego i zaworu przedmuchowego (Purge) (47 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_valves.h`
>
> - **Po co ten plik istnieje:** Definiuje 3 tryby auto-purge (TIME, VOLTAGE, BOTH), kontekst zaworów oraz 9 funkcji sterujących.
> - **Dlaczego napisano go właśnie tak:** Oddziela reguły bezpieczeństwa zaworów od fizycznych pinów GPIO.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler i testy zaworów nie mogłyby się skompilować.

#### `src/core/fccu_valves.h` (linie 1–47): Tryby purge, struktura fccu_valves_ctx_t i deklaracje funkcji

**Kod źródłowy:** `src/core/fccu_valves.h` (linie 1–47)

```c
   1 | #ifndef INZYNIERKA_FCCU_VALVES_H
   2 | #define INZYNIERKA_FCCU_VALVES_H
   3 | 
   4 | #include <stdint.h>
   5 | #include <stdbool.h>
   6 | 
   7 | typedef enum {
   8 |     PURGE_MODE_TIME    = 0,
   9 |     PURGE_MODE_VOLTAGE = 1,
  10 |     PURGE_MODE_BOTH    = 2
  11 | } fccu_purge_mode_t;
  12 | 
  13 | typedef struct {
  14 |     uint8_t  main_valve;
  15 |     uint8_t  purge_valve;
  16 |     uint8_t  purge_mode;
  17 |     uint16_t purge_interval_s;
  18 |     uint16_t purge_duration_ms;
  19 |     uint16_t purge_voltage_threshold_mv;
  20 |     uint8_t  purge_voltage_cooldown_s;
  21 |     uint32_t last_purge_time_ms;
  22 | } fccu_valves_ctx_t;
  23 | 
  24 | void fccu_valves_init(fccu_valves_ctx_t *ctx);
  25 | void fccu_valves_reset_outputs(fccu_valves_ctx_t *ctx);
  26 | void fccu_valves_sync_purge_timer(fccu_valves_ctx_t *ctx, uint32_t now_ms);
  27 | 
  28 | void fccu_valves_set_main(fccu_valves_ctx_t *ctx, uint8_t state);
  29 | void fccu_valves_toggle_main(fccu_valves_ctx_t *ctx);
  30 | 
  31 | bool fccu_valves_set_settings(fccu_valves_ctx_t *ctx,
  32 |                               uint16_t interval_s,
  33 |                               uint16_t duration_ms,
  34 |                               bool has_voltage_cfg,
  35 |                               uint8_t mode,
  36 |                               uint16_t voltage_threshold_mv,
  37 |                               uint8_t voltage_cooldown_s);
  38 | 
  39 | bool fccu_valves_start_purge(fccu_valves_ctx_t *ctx, bool is_running, uint32_t now_ms);
  40 | void fccu_valves_close_purge(fccu_valves_ctx_t *ctx);
  41 | bool fccu_valves_check_auto_purge(fccu_valves_ctx_t *ctx,
  42 |                                   bool is_running,
  43 |                                   uint32_t now_ms,
  44 |                                   bool fc_voltage_valid,
  45 |                                   int32_t fc_voltage_mv);
  46 | 
  47 | #endif //INZYNIERKA_FCCU_VALVES_H
```

**Co robi ten fragment jako całość:** Interfejs modułu zaworów zgodny z DBC `0x521`.

- **Linie 7–11 (`fccu_purge_mode_t`):** 0 = `PURGE_MODE_TIME` (tylko czas), 1 = `PURGE_MODE_VOLTAGE` (tylko napięcie z MCU `0x104`), 2 = `PURGE_MODE_BOTH` (oba równolegle).
- **Linie 13–22 (`fccu_valves_ctx_t`):** Stany obu zaworów (0/1), tryb, interwał [s], czas otwarcia [ms], próg napięcia [mV], cooldown [s] i czas ostatniego przedmuchu.
- **Linie 24–45 (9 funkcji API):** init, `reset_outputs`, `sync_purge_timer`, `set_main`, `toggle_main`, `set_settings` (z Anti-Idiot i `has_voltage_cfg`), `start_purge`, `close_purge`, `check_auto_purge`.

---

### Plik `src/core/fccu_valves.c` — Logika bezpieczeństwa zaworów, Anti-Idiot i auto-purge (126 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_valves.c`
>
> - **Po co ten plik istnieje:** Egzekwuje blokady przedmuchu poza RUNNING, przy zamkniętym zaworze głównym oraz przy napięciu < 5 V; pilnuje granic 10–500 ms.
> - **Dlaczego napisano go właśnie tak:** `reset_outputs()` zeruje wyłącznie stany wyjść bez kasowania zapisanych ustawień użytkownika, a `has_voltage_cfg` zapewnia kompatybilność ze starą 4-bajtową ramką `0x521`.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Sterownik straciłby całą logikę otwierania i przedmuchu wodoru.

#### `src/core/fccu_valves.c` (linie 1–44): init, reset_outputs, sync_purge_timer, set_main, toggle_main

**Kod źródłowy:** `src/core/fccu_valves.c` (linie 1–44)

```c
   1 | #include "fccu_valves.h"
   2 | #include "fccu_config.h"
   3 | #include <string.h>
   4 | 
   5 | void fccu_valves_init(fccu_valves_ctx_t *ctx) {
   6 |     if (ctx == NULL) {
   7 |         return;
   8 |     }
   9 |     memset(ctx, 0, sizeof(*ctx));
  10 |     ctx->purge_mode                 = PURGE_MODE_TIME;
  11 |     ctx->purge_duration_ms          = FCCU_PURGE_DURATION_DEFAULT_MS;
  12 |     ctx->purge_voltage_threshold_mv = FCCU_PURGE_VOLTAGE_DEFAULT_MV;
  13 |     ctx->purge_voltage_cooldown_s   = FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S;
  14 | }
  15 | 
  16 | void fccu_valves_reset_outputs(fccu_valves_ctx_t *ctx) {
  17 |     if (ctx == NULL) {
  18 |         return;
  19 |     }
  20 |     ctx->main_valve = 0U;
  21 |     ctx->purge_valve = 0U;
  22 | }
  23 | 
  24 | void fccu_valves_sync_purge_timer(fccu_valves_ctx_t *ctx, uint32_t now_ms) {
  25 |     if (ctx == NULL) {
  26 |         return;
  27 |     }
  28 |     ctx->last_purge_time_ms = now_ms;
  29 | }
  30 | 
  31 | void fccu_valves_set_main(fccu_valves_ctx_t *ctx, uint8_t state) {
  32 |     if (ctx == NULL) {
  33 |         return;
  34 |     }
  35 |     ctx->main_valve = (state != 0U) ? 1U : 0U;
  36 | }
  37 | 
  38 | void fccu_valves_toggle_main(fccu_valves_ctx_t *ctx) {
  39 |     if (ctx == NULL) {
  40 |         return;
  41 |     }
  42 |     ctx->main_valve = (ctx->main_valve == 0U) ? 1U : 0U;
  43 | }
  44 | 
```

**Co robi ten fragment jako całość:** Podstawowe operacje na kontekście zaworów.

- **Linie 5–14 (init):** Zeruje strukturę (`memset`) i ustawia domyślne: TIME, 100 ms, 20 000 mV, cooldown 5 s (interwał = 0).
- **Linie 16–29 (`reset_outputs`, `sync_purge_timer`):** Zamyka oba zawory (zachowując nastawy) lub ustawia `last_purge_time_ms` = `now_ms` przy otwarciu zaworu głównego.
- **Linie 31–43 (`set_main`, `toggle_main`):** Normalizuje dowolną niezerową wartość do `1U` (a 0 do `0U`) lub przełącza stan na przeciwny przyciskiem.

#### `src/core/fccu_valves.c` (linie 45–90): set_settings (Anti-Idiot), start_purge i close_purge

**Kod źródłowy:** `src/core/fccu_valves.c` (linie 45–90)

```c
  45 | bool fccu_valves_set_settings(fccu_valves_ctx_t *ctx,
  46 |                               uint16_t interval_s,
  47 |                               uint16_t duration_ms,
  48 |                               bool has_voltage_cfg,
  49 |                               uint8_t mode,
  50 |                               uint16_t voltage_threshold_mv,
  51 |                               uint8_t voltage_cooldown_s) {
  52 |     if (ctx == NULL) {
  53 |         return false;
  54 |     }
  55 | 
  56 |     ctx->purge_interval_s = interval_s;
  57 | 
  58 |     if (has_voltage_cfg) {
  59 |         if (mode <= PURGE_MODE_BOTH) {
  60 |             ctx->purge_mode = mode;
  61 |         }
  62 |         ctx->purge_voltage_threshold_mv = voltage_threshold_mv;
  63 |         ctx->purge_voltage_cooldown_s   = (voltage_cooldown_s > 0U)
  64 |                                           ? voltage_cooldown_s
  65 |                                           : FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S;
  66 |     }
  67 | 
  68 |     if (duration_ms >= FCCU_PURGE_DURATION_MIN_MS && duration_ms <= FCCU_PURGE_DURATION_MAX_MS) {
  69 |         ctx->purge_duration_ms = duration_ms;
  70 |         return true;
  71 |     }
  72 |     return false;
  73 | }
  74 | 
  75 | bool fccu_valves_start_purge(fccu_valves_ctx_t *ctx, bool is_running, uint32_t now_ms) {
  76 |     if (ctx == NULL || !is_running || ctx->purge_valve != 0U) {
  77 |         return false;
  78 |     }
  79 |     ctx->purge_valve = 1U;
  80 |     ctx->last_purge_time_ms = now_ms;
  81 |     return true;
  82 | }
  83 | 
  84 | void fccu_valves_close_purge(fccu_valves_ctx_t *ctx) {
  85 |     if (ctx == NULL) {
  86 |         return;
  87 |     }
  88 |     ctx->purge_valve = 0U;
  89 | }
  90 | 
```

**Co robi ten fragment jako całość:** Waliduje konfigurację i blokuje niebezpieczne wyzwalanie purge.

- **Linie 45–73 (`set_settings`):** Zapisuje interwał; gdy `has_voltage_cfg` == `true`, aktualizuje mode (tylko <=2), próg mV i cooldown (0 → domyślne 5 s). Czas otwarcia zapisuje TYLKO gdy mieści się w [10, 500] ms (zwraca `true`), inaczej odrzuca (`false`).
- **Linie 75–89 (`start_purge`, `close_purge`):** `start_purge` otwiera zawór TYLKO gdy `is_running` == `true` oraz zawór jest aktualnie zamknięty (brak retriggera), zapisując `last_purge_time_ms` = `now_ms`. `close_purge` zeruje `purge_valve`.

#### `src/core/fccu_valves.c` (linie 91–126): check_auto_purge() — automatyczny przedmuch TIME / VOLTAGE / BOTH

**Kod źródłowy:** `src/core/fccu_valves.c` (linie 91–126)

```c
  91 | bool fccu_valves_check_auto_purge(fccu_valves_ctx_t *ctx,
  92 |                                   bool is_running,
  93 |                                   uint32_t now_ms,
  94 |                                   bool fc_voltage_valid,
  95 |                                   int32_t fc_voltage_mv) {
  96 |     if (ctx == NULL || !is_running || ctx->main_valve == 0U || ctx->purge_valve != 0U) {
  97 |         return false;
  98 |     }
  99 | 
 100 |     uint32_t elapsed_ms = now_ms - ctx->last_purge_time_ms;
 101 | 
 102 |     /* 1. Tryb czasowy (TIME lub BOTH) */
 103 |     if ((ctx->purge_mode == PURGE_MODE_TIME || ctx->purge_mode == PURGE_MODE_BOTH) &&
 104 |         ctx->purge_interval_s > 0U) {
 105 |         if (elapsed_ms >= ((uint32_t)ctx->purge_interval_s * 1000U)) {
 106 |             return fccu_valves_start_purge(ctx, is_running, now_ms);
 107 |         }
 108 |     }
 109 | 
 110 |     /* 2. Tryb napięciowy z ramki MCU 0x104 (VOLTAGE lub BOTH) */
 111 |     if ((ctx->purge_mode == PURGE_MODE_VOLTAGE || ctx->purge_mode == PURGE_MODE_BOTH) &&
 112 |         fc_voltage_valid &&
 113 |         ctx->purge_voltage_threshold_mv > 0U) {
 114 |         uint32_t cooldown_ms = (uint32_t)((ctx->purge_voltage_cooldown_s > 0U)
 115 |                                           ? ctx->purge_voltage_cooldown_s
 116 |                                           : 1U) * 1000U;
 117 | 
 118 |         if (fc_voltage_mv >= FCCU_PURGE_VOLTAGE_MIN_VALID_MV &&
 119 |             fc_voltage_mv <= (int32_t)ctx->purge_voltage_threshold_mv &&
 120 |             elapsed_ms >= cooldown_ms) {
 121 |             return fccu_valves_start_purge(ctx, is_running, now_ms);
 122 |         }
 123 |     }
 124 | 
 125 |     return false;
 126 | }
```

**Co robi ten fragment jako całość:** Decyduje w pętli głównej, czy pora otworzyć zawór przedmuchowy.

- **Linie 96–100 (4 blokady + `elapsed_ms`):** Natychmiast zwraca `false` poza RUNNING, przy zamkniętym `main_valve` lub otwartym `purge_valve`. Liczy `elapsed_ms` = `now_ms` - `last_purge_time_ms` (bezpieczne przy wraparound).
- **Linie 103–108 (gałąź czasowa):** Dla trybu TIME lub BOTH i interwału > 0 s: gdy minęło `interval_s` × 1000 ms → wywołuje `start_purge()`.
- **Linie 111–123 (gałąź napięciowa):** Dla trybu VOLTAGE lub BOTH, gdy napięcie z MCU jest świeże (`fc_voltage_valid`), próg > 0, napięcie mieści się w [5000 mV .. `threshold_mv`] i minął cooldown → wywołuje `start_purge()`.

---

### Plik `src/core/fccu_fan.h` — Menu logiki chłodzenia (MANUAL, histereza, PID) (35 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_fan.h`
>
> - **Po co ten plik istnieje:** Definiuje 3 tryby wentylatora, strukturę pamięci z rozdzielonymi nastawami ręcznymi i stanem całki PID oraz 8 funkcji.
> - **Dlaczego napisano go właśnie tak:** Oddzielne pola `manual_state`/`manual_duty` pozwalają zatrzymać wentylator w STOPPED i bezbłędnie wznowić go w RUNNING.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler, aktuatory (`clamp_duty`) i testy wentylatora nie mogłyby się skompilować.

#### `src/core/fccu_fan.h` (linie 1–35): Tryby chłodzenia, struktura fccu_fan_ctx_t i API

**Kod źródłowy:** `src/core/fccu_fan.h` (linie 1–35)

```c
   1 | #ifndef INZYNIERKA_FCCU_FAN_H
   2 | #define INZYNIERKA_FCCU_FAN_H
   3 | 
   4 | #include <stdint.h>
   5 | #include <stdbool.h>
   6 | 
   7 | typedef enum {
   8 |     FAN_MODE_MANUAL = 0,
   9 |     FAN_MODE_LINEAR = 1,
  10 |     FAN_MODE_PID    = 2
  11 | } fccu_fan_mode_t;
  12 | 
  13 | typedef struct {
  14 |     uint8_t  mode;
  15 |     uint8_t  state;
  16 |     uint8_t  duty;
  17 |     uint8_t  manual_state;
  18 |     uint8_t  manual_duty;
  19 |     uint16_t p_gain;
  20 |     uint16_t i_gain;
  21 |     uint16_t d_gain;
  22 |     int32_t  pid_integral;
  23 |     int32_t  pid_prev_error;
  24 | } fccu_fan_ctx_t;
  25 | 
  26 | void    fccu_fan_init(fccu_fan_ctx_t *ctx);
  27 | void    fccu_fan_stop(fccu_fan_ctx_t *ctx);
  28 | void    fccu_fan_resume(fccu_fan_ctx_t *ctx);
  29 | void    fccu_fan_set_settings(fccu_fan_ctx_t *ctx, uint8_t mode, uint16_t p, uint16_t i, uint16_t d);
  30 | void    fccu_fan_set_manual(fccu_fan_ctx_t *ctx, uint8_t fan_on);
  31 | void    fccu_fan_set_manual_duty(fccu_fan_ctx_t *ctx, uint8_t fan_on, uint8_t duty_percent);
  32 | uint8_t fccu_fan_clamp_duty(uint8_t duty_percent);
  33 | void    fccu_fan_step(fccu_fan_ctx_t *ctx, bool is_running, bool temp_valid, uint8_t current_temp_c);
  34 | 
  35 | #endif //INZYNIERKA_FCCU_FAN_H
```

**Co robi ten fragment jako całość:** Pełny interfejs modułu wentylatora.

- **Linie 7–11 (`fccu_fan_mode_t`):** 0 = MANUAL, 1 = LINEAR (histereza 35/30°C), 2 = PID (setpoint 30°C).
- **Linie 13–24 (`fccu_fan_ctx_t`):** mode, aktywne state/duty, zapamiętane `manual_state`/`manual_duty`, nastawy P/I/D oraz pamięć PID (`pid_integral`, `pid_prev_error`).
- **Linie 26–33 (8 funkcji):** init, stop, resume, `set_settings`, `set_manual`, `set_manual_duty`, `clamp_duty`, step (z parametrem `temp_valid` dla wykrywania błędu NTC).

---

### Plik `src/core/fccu_fan.c` — Algorytmy wentylatora: MANUAL, histereza, PID z anti-windup i fail-safe NTC (136 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_fan.c`
>
> - **Po co ten plik istnieje:** Wylicza docelową moc PWM (0–100%), chroni przed nakręceniem całki PID (anti-windup) i wymusza awaryjne 100% chłodzenia przy awarii czujnika temperatury.
> - **Dlaczego napisano go właśnie tak:** W trybach automatycznych uszkodzony termistor nie udaje 0°C (co przegrzałoby ogniwo), tylko natychmiast włącza 100% nawiewu.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Chłodzenie ogniwa nie mogłoby działać w żadnym trybie.

#### `src/core/fccu_fan.c` (linie 1–35): init(), stop() i resume()

**Kod źródłowy:** `src/core/fccu_fan.c` (linie 1–35)

```c
   1 | #include "fccu_fan.h"
   2 | #include "fccu_config.h"
   3 | #include <string.h>
   4 | 
   5 | void fccu_fan_init(fccu_fan_ctx_t *ctx) {
   6 |     if (ctx == NULL) {
   7 |         return;
   8 |     }
   9 |     memset(ctx, 0, sizeof(*ctx));
  10 |     ctx->mode = FAN_MODE_MANUAL;
  11 | }
  12 | 
  13 | void fccu_fan_stop(fccu_fan_ctx_t *ctx) {
  14 |     if (ctx == NULL) {
  15 |         return;
  16 |     }
  17 |     ctx->state = 0U;
  18 |     ctx->duty = FCCU_FAN_DUTY_MIN_PCT;
  19 |     ctx->pid_integral = 0;
  20 |     ctx->pid_prev_error = 0;
  21 | }
  22 | 
  23 | void fccu_fan_resume(fccu_fan_ctx_t *ctx) {
  24 |     if (ctx == NULL) {
  25 |         return;
  26 |     }
  27 |     ctx->pid_integral = 0;
  28 |     ctx->pid_prev_error = 0;
  29 | 
  30 |     if (ctx->mode == FAN_MODE_MANUAL) {
  31 |         ctx->state = (ctx->manual_state != 0U && ctx->manual_duty > FCCU_FAN_DUTY_MIN_PCT) ? 1U : 0U;
  32 |         ctx->duty  = (ctx->state != 0U) ? fccu_fan_clamp_duty(ctx->manual_duty) : FCCU_FAN_DUTY_MIN_PCT;
  33 |     }
  34 | }
  35 | 
```

**Co robi ten fragment jako całość:** Zarządzanie stanem przy rozruchu, zatrzymaniu i wznowieniu.

- **Linie 5–11 (init):** Zeruje pamięć i ustawia tryb `FAN_MODE_MANUAL`.
- **Linie 13–21 (stop):** Wyłącza wyjście (0%) i zeruje pamięć PID, ale ZACHOWUJE `manual_state` i `manual_duty`.
- **Linie 23–34 (resume):** Zeruje pamięć PID i w trybie MANUAL odtwarza zapisaną moc ręczną (pilnując, że 0% → state=0).

#### `src/core/fccu_fan.c` (linie 36–77): set_settings(), set_manual_duty(), set_manual(), clamp_duty()

**Kod źródłowy:** `src/core/fccu_fan.c` (linie 36–77)

```c
  36 | void fccu_fan_set_settings(fccu_fan_ctx_t *ctx, uint8_t mode, uint16_t p, uint16_t i, uint16_t d) {
  37 |     if (ctx == NULL) {
  38 |         return;
  39 |     }
  40 |     if (mode <= FAN_MODE_PID) {
  41 |         if (ctx->mode != mode) {
  42 |             ctx->pid_integral = 0;
  43 |             ctx->pid_prev_error = 0;
  44 |         }
  45 |         ctx->mode = mode;
  46 |     }
  47 |     ctx->p_gain = p;
  48 |     ctx->i_gain = i;
  49 |     ctx->d_gain = d;
  50 | 
  51 |     if (ctx->mode == FAN_MODE_MANUAL) {
  52 |         fccu_fan_resume(ctx);
  53 |     }
  54 | }
  55 | 
  56 | void fccu_fan_set_manual_duty(fccu_fan_ctx_t *ctx, uint8_t fan_on, uint8_t duty_percent) {
  57 |     if (ctx == NULL) {
  58 |         return;
  59 |     }
  60 |     uint8_t clamped = fccu_fan_clamp_duty(duty_percent);
  61 |     ctx->manual_state = (fan_on != 0U && clamped > FCCU_FAN_DUTY_MIN_PCT) ? 1U : 0U;
  62 |     ctx->manual_duty  = (ctx->manual_state != 0U) ? clamped : FCCU_FAN_DUTY_MIN_PCT;
  63 | 
  64 |     if (ctx->mode == FAN_MODE_MANUAL) {
  65 |         ctx->state = ctx->manual_state;
  66 |         ctx->duty  = ctx->manual_duty;
  67 |     }
  68 | }
  69 | 
  70 | void fccu_fan_set_manual(fccu_fan_ctx_t *ctx, uint8_t fan_on) {
  71 |     fccu_fan_set_manual_duty(ctx, fan_on, FCCU_FAN_DUTY_MAX_PCT);
  72 | }
  73 | 
  74 | uint8_t fccu_fan_clamp_duty(uint8_t duty_percent) {
  75 |     return (duty_percent > FCCU_FAN_DUTY_MAX_PCT) ? FCCU_FAN_DUTY_MAX_PCT : duty_percent;
  76 | }
  77 | 
```

**Co robi ten fragment jako całość:** Zapis nastaw z CAN i bezpieczne ograniczanie do 100%.

- **Linie 36–54 (`set_settings`):** Ignoruje błędny tryb (>2). Zeruje całkę PID TYLKO przy faktycznej zmianie trybu (strojenie P/I/D w locie zachowuje całkę!). W trybie MANUAL od razu odtwarza nastawę ręczną.
- **Linie 56–68 (`set_manual_duty`):** Przycina duty do 100%. Zarówno `fan_on`==0, jak i duty==0 wyłącza nastawę. Aktywne wyjście zmienia od razu tylko w MANUAL — w LINEAR/PID jedynie zapamiętuje nastawę na przyszłość.
- **Linie 70–76 (`set_manual`, `clamp_duty`):** Skrót na 100% mocy oraz ogranicznik zwracający maks. 100%.

#### `src/core/fccu_fan.c` (linie 78–136): fccu_fan_step() — fail-safe NTC, histereza i PID z anti-windup

**Kod źródłowy:** `src/core/fccu_fan.c` (linie 78–136)

```c
  78 | void fccu_fan_step(fccu_fan_ctx_t *ctx, bool is_running, bool temp_valid, uint8_t current_temp_c) {
  79 |     if (ctx == NULL || !is_running) {
  80 |         return;
  81 |     }
  82 | 
  83 |     if (ctx->mode == FAN_MODE_MANUAL) {
  84 |         return;
  85 |     }
  86 | 
  87 |     /* Błąd czujnika NTC -> wymuś bezpieczne chłodzenie 100% zamiast traktować jako 0 C */
  88 |     if (!temp_valid) {
  89 |         ctx->state = 1U;
  90 |         ctx->duty = FCCU_FAN_DUTY_MAX_PCT;
  91 |         ctx->pid_integral = 0;
  92 |         ctx->pid_prev_error = 0;
  93 |         return;
  94 |     }
  95 | 
  96 |     switch (ctx->mode) {
  97 |         case FAN_MODE_LINEAR:
  98 |             if (current_temp_c >= FCCU_FAN_LINEAR_ON_TEMP_C) {
  99 |                 ctx->state = 1U;
 100 |                 ctx->duty = FCCU_FAN_DUTY_MAX_PCT;
 101 |             } else if (current_temp_c <= FCCU_FAN_LINEAR_OFF_TEMP_C) {
 102 |                 ctx->state = 0U;
 103 |                 ctx->duty = FCCU_FAN_DUTY_MIN_PCT;
 104 |             }
 105 |             break;
 106 | 
 107 |         case FAN_MODE_PID: {
 108 |             int32_t error = (int32_t)current_temp_c - FCCU_FAN_PID_SETPOINT_C;
 109 |             ctx->pid_integral += error;
 110 | 
 111 |             int32_t p_term = (int32_t)ctx->p_gain * error;
 112 |             int32_t i_term = (int32_t)ctx->i_gain * ctx->pid_integral;
 113 |             int32_t d_term = (int32_t)ctx->d_gain * (error - ctx->pid_prev_error);
 114 | 
 115 |             ctx->pid_prev_error = error;
 116 |             int32_t output = p_term + i_term + d_term;
 117 | 
 118 |             if (output >= (int32_t)FCCU_FAN_DUTY_MAX_PCT) {
 119 |                 output = (int32_t)FCCU_FAN_DUTY_MAX_PCT;
 120 |                 if (error > 0) {
 121 |                     ctx->pid_integral -= error;
 122 |                 }
 123 |             } else if (error <= 0 || output <= (int32_t)FCCU_FAN_DUTY_MIN_PCT) {
 124 |                 output = (int32_t)FCCU_FAN_DUTY_MIN_PCT;
 125 |                 ctx->pid_integral = 0;
 126 |             }
 127 | 
 128 |             ctx->duty = (uint8_t)output;
 129 |             ctx->state = (ctx->duty > 0U) ? 1U : 0U;
 130 |             break;
 131 |         }
 132 | 
 133 |         default:
 134 |             break;
 135 |     }
 136 | }
```

**Co robi ten fragment jako całość:** Krok obliczeniowy wywoływany co 50 ms podczas pracy.

- **Linie 79–85 (strażniki):** Poza RUNNING oraz w trybie MANUAL nic nie zmienia.
- **Linie 87–94 (awaria NTC → 100%!):** Gdy `temp_valid` == `false`, natychmiast ustawia 100% mocy (state=1, duty=100) i zeruje stan PID.
- **Linie 97–105 (`FAN_MODE_LINEAR` — histereza):** Temp >= 35°C → 100%; temp <= 30°C → 0%; między 31 a 34°C utrzymuje poprzedni stan.
- **Linie 107–131 (`FAN_MODE_PID` + anti-windup):** Liczy error = temp - 30, powiększa `pid_integral`, wylicza P, I oraz D = `d_gain` × (error - `prev_error`). Gdy wynik >= 100%: przycina do 100 i cofa dodanie błędu (`pid_integral` -= error — anti-windup!). Gdy error <= 0 lub wynik <= 0: ustawia 0% i zeruje całkę.

---

### Plik `src/core/fccu_flow.h` — Menu kalkulatora przepływu i zużycia wodoru (26 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_flow.h`
>
> - **Po co ten plik istnieje:** Definiuje strukturę `fccu_flow_ctx_t` (skale x100 i x1000 oraz 64-bitowy licznik impulsów) i 7 funkcji obliczeniowych.
> - **Dlaczego napisano go właśnie tak:** Wspiera zarówno szybki pomiar z okresu między impulsami (`0x507` w skali 0,001 Ln/min), jak i sumaryczną objętość (`0x506` w skali 0,001 Ln).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Wątek 100 Hz i telemetria 1 Hz nie miałyby funkcji przeliczających impulsy.

#### `src/core/fccu_flow.h` (linie 1–26): Kontekst fccu_flow_ctx_t i 7 funkcji

**Kod źródłowy:** `src/core/fccu_flow.h` (linie 1–26)

```c
   1 | //
   2 | // Created by pawel on 19/11/2026.
   3 | //
   4 | 
   5 | #ifndef INZYNIERKA_FCCU_FLOW_H
   6 | #define INZYNIERKA_FCCU_FLOW_H
   7 | 
   8 | #include <stdint.h>
   9 | 
  10 | typedef struct {
  11 |     uint16_t current_flow_x100;        /* Skala 0.01 Ln/min (ramka 0x502) */
  12 |     uint32_t current_flow_x1000;       /* Skala 0.001 Ln/min (ramka 0x507) */
  13 |     uint32_t total_volume_x1000;       /* Skala 0.001 Ln = mLn (ramka 0x506) */
  14 |     uint32_t total_volume_consumed_ln; /* Kompatybilność wsteczna: skala 0.01 Ln */
  15 |     uint64_t total_pulses;
  16 | } fccu_flow_ctx_t;
  17 | 
  18 | void     fccu_flow_init(fccu_flow_ctx_t *ctx);
  19 | void     fccu_flow_reset_volume(fccu_flow_ctx_t *ctx);
  20 | uint16_t fccu_flow_calc_x100(uint32_t current_hz);
  21 | uint32_t fccu_flow_calc_x1000_from_period_us(uint32_t period_us);
  22 | uint32_t fccu_flow_calc_volume_x1000(uint64_t total_pulses);
  23 | void     fccu_flow_update_1s(fccu_flow_ctx_t *ctx, uint32_t pulses_per_sec);
  24 | void     fccu_flow_update_fast(fccu_flow_ctx_t *ctx, uint32_t effective_period_us, uint64_t total_pulses);
  25 | 
  26 | #endif //INZYNIERKA_FCCU_FLOW_H
```

**Co robi ten fragment jako całość:** Nagłówek modułu przepływomierza.

- **Linie 10–16 (`fccu_flow_ctx_t`):** Przepływ x100 i x1000, objętość x1000 (`0x506`) i stara x100 oraz `uint64_t` `total_pulses`.
- **Linie 18–24 (7 funkcji):** init, `reset_volume`, `calc_x100`, `calc_x1000_from_period_us`, `calc_volume_x1000`, `update_1s`, `update_fast`.

---

### Plik `src/core/fccu_flow.c` — Obliczenia przepływu i objętości H2 na arytmetyce 64-bitowej (66 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_flow.c`
>
> - **Po co ten plik istnieje:** Przelicza okres między impulsami [us] i łączną liczbę impulsów bez użycia `float`, bez dzielenia przez zero i z bezpiecznym przycinaniem do limitów uint16/uint32.
> - **Dlaczego napisano go właśnie tak:** Użycie 64-bitowego `uint64_t` w pośrednich dzieleniach (60 000 000 000 / (okres × K)) daje pełną dokładność od 0,060 do 60 000 Ln/min bez przepełnień.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Ramki `0x506` i `0x507` nie mogłyby zostać wyliczone.

#### `src/core/fccu_flow.c` (linie 1–44): init, reset_volume oraz 3 czyste funkcje matematyczne

**Kod źródłowy:** `src/core/fccu_flow.c` (linie 1–44)

```c
   1 | #include "fccu_flow.h"
   2 | #include "fccu_config.h"
   3 | #include <stddef.h>
   4 | #include <string.h>
   5 | 
   6 | void fccu_flow_init(fccu_flow_ctx_t *ctx) {
   7 |     if (ctx == NULL) {
   8 |         return;
   9 |     }
  10 |     memset(ctx, 0, sizeof(*ctx));
  11 | }
  12 | 
  13 | void fccu_flow_reset_volume(fccu_flow_ctx_t *ctx) {
  14 |     if (ctx == NULL) {
  15 |         return;
  16 |     }
  17 |     ctx->total_volume_x1000 = 0U;
  18 |     ctx->total_volume_consumed_ln = 0U;
  19 |     ctx->total_pulses = 0ULL;
  20 | }
  21 | 
  22 | uint16_t fccu_flow_calc_x100(uint32_t current_hz) {
  23 |     uint32_t flow = (current_hz * FCCU_FLOW_SCALE_X100) / FCCU_FLOW_K_FACTOR;
  24 |     return (flow > UINT16_MAX) ? UINT16_MAX : (uint16_t)flow;
  25 | }
  26 | 
  27 | uint32_t fccu_flow_calc_x1000_from_period_us(uint32_t period_us) {
  28 |     if (period_us == 0U || FCCU_FLOW_K_FACTOR == 0U) {
  29 |         return 0U;
  30 |     }
  31 |     /* flow [Ln/min] = (1e6 / period_us) * 60 / K -> x1000 = 60e9 / (period_us * K) */
  32 |     uint64_t denom = (uint64_t)period_us * (uint64_t)FCCU_FLOW_K_FACTOR;
  33 |     uint64_t flow_x1000 = 60000000000ULL / denom;
  34 |     return (flow_x1000 > UINT32_MAX) ? UINT32_MAX : (uint32_t)flow_x1000;
  35 | }
  36 | 
  37 | uint32_t fccu_flow_calc_volume_x1000(uint64_t total_pulses) {
  38 |     if (FCCU_FLOW_K_FACTOR == 0U) {
  39 |         return 0U;
  40 |     }
  41 |     uint64_t vol_x1000 = (total_pulses * 1000ULL) / (uint64_t)FCCU_FLOW_K_FACTOR;
  42 |     return (vol_x1000 > UINT32_MAX) ? UINT32_MAX : (uint32_t)vol_x1000;
  43 | }
  44 | 
```

**Co robi ten fragment jako całość:** Zerowanie i bezbłędne przeliczniki impulsów na litry.

- **Linie 6–20 (init, `reset_volume`):** Zerują całą strukturę lub samą objętość/impulsy (zostawiając bieżący przepływ).
- **Linie 22–25 (`calc_x100`):** Przelicza Hz na [0,01 Ln/min] z przycięciem do `UINT16_MAX`.
- **Linie 27–35 (`calc_x1000_from_period_us`):** Jeśli okres==0 lub K==0 zwraca 0. Wylicza 60 000 000 `000ULL` / (`period_us` × K) z saturacją do `UINT32_MAX`.
- **Linie 37–43 (`calc_volume_x1000`):** Wylicza (`total_pulses` × `1000ULL`) / K z saturacją do `UINT32_MAX`.

#### `src/core/fccu_flow.c` (linie 45–66): update_1s() i update_fast()

**Kod źródłowy:** `src/core/fccu_flow.c` (linie 45–66)

```c
  45 | void fccu_flow_update_1s(fccu_flow_ctx_t *ctx, uint32_t pulses_per_sec) {
  46 |     if (ctx == NULL) {
  47 |         return;
  48 |     }
  49 |     ctx->total_pulses += pulses_per_sec;
  50 |     ctx->current_flow_x100 = fccu_flow_calc_x100(pulses_per_sec);
  51 |     ctx->current_flow_x1000 = (uint32_t)ctx->current_flow_x100 * 10U;
  52 |     ctx->total_volume_x1000 = fccu_flow_calc_volume_x1000(ctx->total_pulses);
  53 |     ctx->total_volume_consumed_ln = ctx->total_volume_x1000 / 10U;
  54 | }
  55 | 
  56 | void fccu_flow_update_fast(fccu_flow_ctx_t *ctx, uint32_t effective_period_us, uint64_t total_pulses) {
  57 |     if (ctx == NULL) {
  58 |         return;
  59 |     }
  60 |     ctx->total_pulses = total_pulses;
  61 |     ctx->current_flow_x1000 = fccu_flow_calc_x1000_from_period_us(effective_period_us);
  62 |     uint32_t flow_x100 = (ctx->current_flow_x1000 + 5U) / 10U;
  63 |     ctx->current_flow_x100 = (flow_x100 > UINT16_MAX) ? UINT16_MAX : (uint16_t)flow_x100;
  64 |     ctx->total_volume_x1000 = fccu_flow_calc_volume_x1000(total_pulses);
  65 |     ctx->total_volume_consumed_ln = ctx->total_volume_x1000 / 10U;
  66 | }
```

**Co robi ten fragment jako całość:** Aktualizacja wszystkich pól kontekstu przepływu.

- **Linie 45–54 (`update_1s`):** Dolicza impulsy z ostatniej sekundy i aktualizuje wszystkie pola.
- **Linie 56–66 (`update_fast`):** Wpisuje absolutną liczbę impulsów z przerwania, wylicza `current_flow_x1000`, zaokrągla do x100 wzorem (`flow_x1000` + `5U`) / `10U` (poprawne zaokrąglenie od .5 w górę!) i aktualizuje objętość.

---

### Plik `src/core/fccu_scaling.h` — Przeliczniki mV ADC na bary, wolty, ampery i temperaturę NTC (100 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_scaling.h`
>
> - **Po co ten plik istnieje:** Zestaw funkcji `static inline` przeliczających surowe miliwolty z przetworników ADC/ADS1015 na jednostki fizyczne oraz walidujących zakres pomiarowy termistora NTC (0, 3070) mV.
> - **Dlaczego napisano go właśnie tak:** Umieszczenie `calc_fc_temp_x100()` w `src/core`/ sprawia, że firmware i testy ztest wykonują dokładnie tę samą matematykę NTC, a `int64_t` w `calc_pressure_x100()` eliminuje ryzyko przepełnienia przy 350 bar.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler i `fccu_sensors.c` nie potrafiłyby przeliczać odczytów analogowych.

#### `src/core/fccu_scaling.h` (linie 1–42): Dzielniki napięcia, napięcie stosu, ciśnienie LP/HP i prąd

**Kod źródłowy:** `src/core/fccu_scaling.h` (linie 1–42)

```c
   1 | #ifndef INZYNIERKA_FCCU_SCALING_H
   2 | #define INZYNIERKA_FCCU_SCALING_H
   3 | 
   4 | #include <stdbool.h>
   5 | #include <stddef.h>
   6 | #include <stdint.h>
   7 | #include "fccu_config.h"
   8 | 
   9 | static inline int32_t scale_div_10k_15k_mv(int32_t adc_mv) {
  10 |     return (adc_mv * FCCU_DIV_10K_15K_NUM) / FCCU_DIV_10K_15K_DEN;
  11 | }
  12 | 
  13 | /* Zwraca napięcie stosu w [V * 100] (skala DBC 0.01 V) */
  14 | static inline int16_t calc_fc_voltage_x100(int32_t adc_mv) {
  15 |     int32_t vin_mv = (adc_mv * FCCU_DIV_FC_V_NUM) / FCCU_DIV_FC_V_DEN;
  16 |     return (int16_t)(vin_mv / 10); /* mV / 10 == V * 100 */
  17 | }
  18 | 
  19 | /* Zwraca ciśnienie w [bar * 100] (skala DBC 0.01 bar) */
  20 | static inline uint16_t calc_pressure_x100(int32_t adc_mv, int32_t mv_min, int32_t mv_max, int32_t max_bar_x100) {
  21 |     if (mv_max <= mv_min || max_bar_x100 <= 0) {
  22 |         return 0U;
  23 |     }
  24 | 
  25 |     int32_t vin_mv = scale_div_10k_15k_mv(adc_mv);
  26 |     if (vin_mv <= mv_min) {
  27 |         return 0U;
  28 |     }
  29 |     if (vin_mv >= mv_max) {
  30 |         return (uint16_t)max_bar_x100;
  31 |     }
  32 | 
  33 |     int64_t num = (int64_t)(vin_mv - mv_min) * (int64_t)max_bar_x100;
  34 |     return (uint16_t)(num / (int64_t)(mv_max - mv_min));
  35 | }
  36 | 
  37 | /* Zwraca prąd ogniwa w [A * 100] (skala DBC 0.01 A) */
  38 | static inline int16_t calc_fc_current_x100(int32_t adc_mv) {
  39 |     int32_t vin_mv = scale_div_10k_15k_mv(adc_mv);
  40 |     return (int16_t)(((vin_mv - FCCU_FC_C_ZERO_MV) * 100) / FCCU_FC_C_SENS_MV_PER_A);
  41 | }
  42 | 
```

**Co robi ten fragment jako całość:** Cztery szybkie funkcje całkowitoliczbowe.

- **Linie 9–17 (`scale_div_10k_15k_mv`, `calc_fc_voltage_x100`):** Odtwarzają napięcie sprzed dzielników 5/3 oraz 121/43 (mV / 10 = V × 100).
- **Linie 20–35 (`calc_pressure_x100`):** Chroni przed błędnym zakresem (`mv_max` <= `mv_min`), przycina poniżej 0,5 V do 0 i powyżej 4,5 V do maksimum, a pośrodku liczy proporcję na `int64_t`.
- **Linie 38–41 (`calc_fc_current_x100`):** Przelicza napięcie czujnika prądu względem zera 2500 mV (100 mV/A → skala 0,01 A).

#### `src/core/fccu_scaling.h` (linie 43–60): Lekkie przybliżenie logarytmu fccu_approx_ln()

**Kod źródłowy:** `src/core/fccu_scaling.h` (linie 43–60)

```c
  43 | #if !FCCU_FC_TEMP_TYPE_PT1000
  44 | static inline float fccu_approx_ln(float x) {
  45 |     int k = 0;
  46 |     while (x > 1.5f) {
  47 |         x *= 0.5f;
  48 |         k++;
  49 |     }
  50 |     while (x < 0.75f) {
  51 |         x *= 2.0f;
  52 |         k--;
  53 |     }
  54 |     float y  = (x - 1.0f) / (x + 1.0f);
  55 |     float y2 = y * y;
  56 |     float s  = y * (1.0f + y2 * ((1.0f / 3.0f) + y2 * ((1.0f / 5.0f) + y2 * (1.0f / 7.0f))));
  57 |     return 2.0f * s + (float)k * 0.69314718f;
  58 | }
  59 | #endif
  60 | 
```

**Co robi ten fragment jako całość:** Oblicza `ln(x)` dla krzywej NTC bez ciężkiej biblioteki libm.

- **Linie 44–58 (`fccu_approx_ln`):** Sprowadza x do przedziału [0,75 .. 1,5] przez potęgi dwójki (licznik k) i wylicza 4-wyrazowy szereg 2*(y + y^3/3 + y^5/5 + y^7/7) + `k*ln`(2).

#### `src/core/fccu_scaling.h` (linie 61–100): calc_fc_temp_x100() — walidacja zakresu i matematyka termistora NTC

**Kod źródłowy:** `src/core/fccu_scaling.h` (linie 61–100)

```c
  61 | /* Przelicza napięcie ADC termistora ogniwa [mV] na temperaturę [degC * 100].
  62 |  * Zwraca false, gdy pomiar wypada poza dopuszczalnym zakresem (0, 3070) mV. */
  63 | static inline bool calc_fc_temp_x100(int32_t adc_mv, int16_t *out_temp_x100) {
  64 |     if (out_temp_x100 == NULL) {
  65 |         return false;
  66 |     }
  67 | 
  68 |     if (adc_mv <= 0 || adc_mv >= FCCU_FC_TEMP_ADC_MAX_MV) {
  69 |         return false;
  70 |     }
  71 | 
  72 |     float v_sens = ((float)adc_mv * (float)FCCU_FC_TEMP_OPAMP_GAIN_DEN) /
  73 |                    (float)FCCU_FC_TEMP_OPAMP_GAIN_NUM;
  74 |     if (v_sens <= 1.0f || v_sens >= (float)(FCCU_FC_TEMP_VCC_MV - 1)) {
  75 |         return false;
  76 |     }
  77 | 
  78 |     float r_th = (float)FCCU_FC_TEMP_PULLUP_OHM * v_sens /
  79 |                  ((float)FCCU_FC_TEMP_VCC_MV - v_sens);
  80 |     float temp_c;
  81 | 
  82 | #if FCCU_FC_TEMP_TYPE_PT1000
  83 |     temp_c = (r_th - (float)FCCU_FC_TEMP_R25_OHM) / 3.851f;
  84 | #else
  85 |     float inv_t = (1.0f / 298.15f) +
  86 |                   (fccu_approx_ln(r_th / (float)FCCU_FC_TEMP_R25_OHM) / (float)FCCU_FC_TEMP_NTC_BETA_K);
  87 |     temp_c = (1.0f / inv_t) - 273.15f;
  88 | #endif
  89 | 
  90 |     if (temp_c < -50.0f) {
  91 |         temp_c = -50.0f;
  92 |     } else if (temp_c > 200.0f) {
  93 |         temp_c = 200.0f;
  94 |     }
  95 | 
  96 |     *out_temp_x100 = (int16_t)(temp_c * 100.0f);
  97 |     return true;
  98 | }
  99 | 
 100 | #endif //INZYNIERKA_FCCU_SCALING_H
```

**Co robi ten fragment jako całość:** Zamienia napięcie z `GPIO10` [mV] na temperaturę [°C × 100] i wykrywa awarię czujnika.

- **Linie 64–70 (walidacja `NULL` i zakresu 0 < `adc_mv` < 3070):** Poza zakresem (zwarcie <=0 mV lub odpięty czujnik >=3070 mV) zwraca `false` bez nadpisywania `*out_temp_x100`.
- **Linie 72–79 (cofnięcie wzmocnienia 11x i rezystancja R_th):** Dzieli przez 11 (wzmocnienie IC2), sprawdza czy `v_sens` jest w (1, 3299) mV i wylicza R_th = 10000 × `v_sens` / (3300 - `v_sens`).
- **Linie 82–98 (wzór Beta / Pt1000 i clamp [-50, +200]°C):** Liczy temperaturę ze wzoru Beta=3950 K (lub liniowo dla Pt1000), przycina do [-50, +200]°C, zapisuje jako × 100 i zwraca `true`.

---

### Plik `src/core/fccu_controller.h` — Menu głównego kontrolera FCCU i tabela wtyczek sprzętowych HAL (62 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_controller.h`
>
> - **Po co ten plik istnieje:** Definiuje 14 wskaźników na funkcje sprzętowe (`fccu_controller_hal_t`), główną strukturę sterownika `fccu_controller_t` oraz 7 funkcji sterujących całym cyklem pracy.
> - **Dlaczego napisano go właśnie tak:** Dzięki wstrzykiwaniu zależności HAL ta sama logika działa na prawdziwym ESP32-S3 i w testach automatycznych QEMU.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** `main.c`, `fccu_controller.c` i `test_fccu_control_loop.c` nie mogłyby się skompilować.

#### `src/core/fccu_controller.h` (linie 1–37): Nagłówki i 14 wtyczek interfejsu HAL (fccu_controller_hal_t)

**Kod źródłowy:** `src/core/fccu_controller.h` (linie 1–37)

```c
   1 | #ifndef INZYNIERKA_FCCU_CONTROLLER_H
   2 | #define INZYNIERKA_FCCU_CONTROLLER_H
   3 | 
   4 | #include <stdbool.h>
   5 | #include <stdint.h>
   6 | #include <zephyr/sys/atomic.h>
   7 | 
   8 | #include "fccu_events.h"
   9 | #include "core/fccu_state.h"
  10 | #include "core/fccu_valves.h"
  11 | #include "core/fccu_fan.h"
  12 | #include "core/fccu_flow.h"
  13 | #include "bsp/fccu_sensors.h"
  14 | #include "bsp/fccu_storage.h"
  15 | #include "comm/fccu_can.h"
  16 | 
  17 | typedef struct {
  18 |     void (*set_main_valve)(uint8_t state);
  19 |     void (*set_purge_valve)(uint8_t state);
  20 |     void (*schedule_purge_close)(uint16_t duration_ms);
  21 |     void (*set_fan_duty)(uint8_t duty_percent);
  22 |     void (*emergency_stop)(void);
  23 | 
  24 |     void (*can_send_state)(uint8_t state, uint8_t main_valve, uint8_t purge_valve,
  25 |                            uint8_t fan_state, uint8_t fan_duty);
  26 |     void (*can_send_telemetry)(const fccu_telemetry_t *tel);
  27 |     bool (*can_get_mcu_fc_voltage_mv)(int32_t *out_mv, uint32_t now_ms);
  28 | 
  29 |     void (*sensors_read_all)(fccu_sensors_data_t *out);
  30 |     void (*sensors_read_temp)(fccu_sensors_data_t *out);
  31 |     void (*sensors_read_slow)(fccu_sensors_data_t *out);
  32 |     void (*sensors_get_flow_snapshot)(fccu_flow_snapshot_t *out);
  33 | 
  34 |     bool (*storage_load)(fccu_persisted_cfg_t *out);
  35 |     int  (*storage_save)(const fccu_persisted_cfg_t *cfg);
  36 | } fccu_controller_hal_t;
  37 | 
```

**Co robi ten fragment jako całość:** Kompletny kontrakt między czystą logiką a warstwą sprzętową.

- **Linie 17–22 (aktuatory):** `set_main_valve`, `set_purge_valve`, `schedule_purge_close`, `set_fan_duty`, `emergency_stop`.
- **Linie 24–27 (CAN):** `can_send_state`, `can_send_telemetry`, `can_get_mcu_fc_voltage_mv`.
- **Linie 29–32 (czujniki):** `sensors_read_all`, `sensors_read_temp`, `sensors_read_slow`, `sensors_get_flow_snapshot`.
- **Linie 34–35 (Flash NVS):** `storage_load` oraz `storage_save`.

#### `src/core/fccu_controller.h` (linie 38–62): Struktura fccu_controller_t i 7 funkcji publicznych

**Kod źródłowy:** `src/core/fccu_controller.h` (linie 38–62)

```c
  38 | typedef struct {
  39 |     fccu_state_ctx_t      state_ctx;
  40 |     fccu_valves_ctx_t     valves_ctx;
  41 |     fccu_fan_ctx_t        fan_ctx;
  42 |     fccu_flow_ctx_t       flow_ctx;
  43 |     fccu_sensors_data_t   sensors_data;
  44 | 
  45 |     fccu_state_t          prev_state;
  46 |     uint32_t              last_10ms_tick_ms;
  47 |     uint32_t              last_50ms_tick_ms;
  48 |     uint32_t              last_100ms_tick_ms;
  49 |     uint32_t              last_1000ms_tick_ms;
  50 | 
  51 |     fccu_controller_hal_t hal;
  52 | } fccu_controller_t;
  53 | 
  54 | void fccu_controller_init(fccu_controller_t *ctrl, const fccu_controller_hal_t *hal);
  55 | bool fccu_controller_load_settings(fccu_controller_t *ctrl);
  56 | int  fccu_controller_save_settings(const fccu_controller_t *ctrl);
  57 | void fccu_controller_start(fccu_controller_t *ctrl, uint32_t boot_ms);
  58 | void fccu_controller_handle_event(fccu_controller_t *ctrl, const fccu_event_t *evt);
  59 | void fccu_controller_process_crit_flags(fccu_controller_t *ctrl, atomic_t *crit_flags, uint32_t now_ms);
  60 | void fccu_controller_tick(fccu_controller_t *ctrl, uint32_t now_ms);
  61 | 
  62 | #endif //INZYNIERKA_FCCU_CONTROLLER_H
```

**Co robi ten fragment jako całość:** Zbiera wszystkie konteksty, 4 liczniki okresów pętli i kopię HAL.

- **Linie 39–43 (konteksty):** `state_ctx`, `valves_ctx`, `fan_ctx`, `flow_ctx`, `sensors_data`.
- **Linie 45–51 (`prev_state`, 4 liczniki ticków, hal):** Śledzenie zmiany stanu oraz niezależne stopery 10/50/100/1000 ms.
- **Linie 54–60 (7 funkcji API):** init, `load_settings`, `save_settings`, start, `handle_event`, `process_crit_flags`, tick.

---

### Plik `src/core/fccu_controller.c` — Główny koordynator całej logiki FCCU — zdarzenia, flagi krytyczne, failsafe i pętla (438 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/core/fccu_controller.c`
>
> - **Po co ten plik istnieje:** Spina wszystkie moduły logiki, obsługuje 9 typów zdarzeń, zapasowe flagi atomowe, failsafe 3000 ms, zapis/odczyt Flash oraz harmonogram 10/100/50/1000 ms.
> - **Dlaczego napisano go właśnie tak:** Pomiar NTC (100 ms) stoi celowo PRZED krokiem wentylatora (50 ms), więc błąd czujnika natychmiast uruchamia 100% chłodzenia bez 50 ms opóźnienia.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Program straciłby całą logikę działania i orkiestrację pętli.

#### `src/core/fccu_controller.c` (linie 1–55): Funkcje prywatne: hal_send_state, get_fan_temp_c, trigger_purge

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 1–55)

```c
   1 | #include "core/fccu_controller.h"
   2 | #include "core/fccu_scaling.h"
   3 | #include "fccu_config.h"
   4 | 
   5 | #include <errno.h>
   6 | #include <string.h>
   7 | #include <zephyr/logging/log.h>
   8 | 
   9 | LOG_MODULE_REGISTER(fccu_controller, LOG_LEVEL_INF);
  10 | 
  11 | static void hal_send_state(const fccu_controller_t *ctrl) {
  12 |     if (ctrl->hal.can_send_state != NULL) {
  13 |         ctrl->hal.can_send_state((uint8_t)ctrl->state_ctx.state,
  14 |                                  ctrl->valves_ctx.main_valve,
  15 |                                  ctrl->valves_ctx.purge_valve,
  16 |                                  ctrl->fan_ctx.state,
  17 |                                  ctrl->fan_ctx.duty);
  18 |     }
  19 | }
  20 | 
  21 | static bool get_fan_temp_c(const fccu_controller_t *ctrl, uint8_t *out_temp_c) {
  22 |     if (ctrl == NULL || out_temp_c == NULL) {
  23 |         return false;
  24 |     }
  25 | 
  26 | #if FCCU_USE_FC_TEMP
  27 |     if (!ctrl->sensors_data.fc_temp_valid) {
  28 |         *out_temp_c = 0U;
  29 |         return false;
  30 |     }
  31 |     int16_t temp_x100 = ctrl->sensors_data.fc_temp_x100;
  32 | #else
  33 |     if (!ctrl->sensors_data.ambient_valid) {
  34 |         *out_temp_c = 0U;
  35 |         return false;
  36 |     }
  37 |     int16_t temp_x100 = ctrl->sensors_data.ambient_temp_x100;
  38 | #endif
  39 |     *out_temp_c = (temp_x100 > 0) ? (uint8_t)(temp_x100 / 100) : 0U;
  40 |     return true;
  41 | }
  42 | 
  43 | static void trigger_purge(fccu_controller_t *ctrl, uint32_t now_ms) {
  44 |     bool is_running = (ctrl->state_ctx.state == STATE_RUNNING);
  45 |     if (fccu_valves_start_purge(&ctrl->valves_ctx, is_running, now_ms)) {
  46 |         if (ctrl->hal.set_purge_valve != NULL) {
  47 |             ctrl->hal.set_purge_valve(1U);
  48 |         }
  49 |         if (ctrl->hal.schedule_purge_close != NULL) {
  50 |             ctrl->hal.schedule_purge_close(ctrl->valves_ctx.purge_duration_ms);
  51 |         }
  52 |         hal_send_state(ctrl);
  53 |     }
  54 | }
  55 | 
```

**Co robi ten fragment jako całość:** Trzy pomocnicze narzędzia eliminujące powtarzanie kodu.

- **Linie 11–19 (`hal_send_state`):** Wysyła ramkę stanu `0x500` przez HAL, jeśli wtyczka nie jest `NULL`.
- **Linie 21–41 (`get_fan_temp_c`):** Sprawdza ważność pomiaru (`fc_temp_valid` lub `ambient_valid`) — zwraca `false` przy błędzie czujnika, co włącza 100% chłodzenia; dodatnie wartości dzieli przez 100, ujemne zamienia na `0U` (ochrona `uint8_t`).
- **Linie 43–54 (`trigger_purge`):** W RUNNING prosi `fccu_valves_start_purge()` o zgodę; jeśli tak — otwiera zawór, planuje timer zamknięcia i wysyła `0x500`.

#### `src/core/fccu_controller.c` (linie 56–130): init(), load_settings() i save_settings()

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 56–130)

```c
  56 | void fccu_controller_init(fccu_controller_t *ctrl, const fccu_controller_hal_t *hal) {
  57 |     if (ctrl == NULL) {
  58 |         return;
  59 |     }
  60 | 
  61 |     memset(ctrl, 0, sizeof(*ctrl));
  62 |     if (hal != NULL) {
  63 |         ctrl->hal = *hal;
  64 |     }
  65 | 
  66 |     fccu_state_init(&ctrl->state_ctx);
  67 |     fccu_valves_init(&ctrl->valves_ctx);
  68 |     fccu_fan_init(&ctrl->fan_ctx);
  69 |     fccu_flow_init(&ctrl->flow_ctx);
  70 |     ctrl->prev_state = STATE_INIT;
  71 | }
  72 | 
  73 | bool fccu_controller_load_settings(fccu_controller_t *ctrl) {
  74 |     if (ctrl == NULL || ctrl->hal.storage_load == NULL) {
  75 |         return false;
  76 |     }
  77 | 
  78 |     fccu_persisted_cfg_t cfg;
  79 |     if (!ctrl->hal.storage_load(&cfg)) {
  80 |         return false;
  81 |     }
  82 | 
  83 |     fccu_fan_set_settings(&ctrl->fan_ctx, cfg.fan_mode, cfg.fan_p_gain, cfg.fan_i_gain, cfg.fan_d_gain);
  84 |     fccu_fan_set_manual_duty(&ctrl->fan_ctx, cfg.fan_manual_on, cfg.fan_manual_duty);
  85 |     fccu_fan_resume(&ctrl->fan_ctx);
  86 | 
  87 |     fccu_valves_set_settings(&ctrl->valves_ctx,
  88 |                              cfg.purge_interval_s,
  89 |                              cfg.purge_duration_ms,
  90 |                              true,
  91 |                              cfg.purge_mode,
  92 |                              cfg.purge_voltage_threshold_mv,
  93 |                              cfg.purge_voltage_cooldown_s);
  94 | 
  95 |     LOG_INF("Restored Flash cfg: fan(mode=%u on=%u duty=%u P=%u I=%u D=%u) purge(mode=%u int=%us dur=%ums thr=%umV cd=%us)",
  96 |             ctrl->fan_ctx.mode, ctrl->fan_ctx.manual_state, ctrl->fan_ctx.manual_duty,
  97 |             ctrl->fan_ctx.p_gain, ctrl->fan_ctx.i_gain, ctrl->fan_ctx.d_gain,
  98 |             ctrl->valves_ctx.purge_mode, ctrl->valves_ctx.purge_interval_s, ctrl->valves_ctx.purge_duration_ms,
  99 |             ctrl->valves_ctx.purge_voltage_threshold_mv, ctrl->valves_ctx.purge_voltage_cooldown_s);
 100 |     return true;
 101 | }
 102 | 
 103 | int fccu_controller_save_settings(const fccu_controller_t *ctrl) {
 104 |     if (ctrl == NULL || ctrl->hal.storage_save == NULL) {
 105 |         return -ENODEV;
 106 |     }
 107 | 
 108 |     fccu_persisted_cfg_t cfg;
 109 |     memset(&cfg, 0, sizeof(cfg));
 110 |     cfg.fan_mode                   = ctrl->fan_ctx.mode;
 111 |     cfg.fan_manual_on              = ctrl->fan_ctx.manual_state;
 112 |     cfg.fan_manual_duty            = ctrl->fan_ctx.manual_duty;
 113 |     cfg.fan_p_gain                 = ctrl->fan_ctx.p_gain;
 114 |     cfg.fan_i_gain                 = ctrl->fan_ctx.i_gain;
 115 |     cfg.fan_d_gain                 = ctrl->fan_ctx.d_gain;
 116 |     cfg.purge_mode                 = ctrl->valves_ctx.purge_mode;
 117 |     cfg.purge_interval_s           = ctrl->valves_ctx.purge_interval_s;
 118 |     cfg.purge_duration_ms          = ctrl->valves_ctx.purge_duration_ms;
 119 |     cfg.purge_voltage_threshold_mv = ctrl->valves_ctx.purge_voltage_threshold_mv;
 120 |     cfg.purge_voltage_cooldown_s   = ctrl->valves_ctx.purge_voltage_cooldown_s;
 121 | 
 122 |     int rc = ctrl->hal.storage_save(&cfg);
 123 |     if (rc != 0) {
 124 |         LOG_ERR("Failed to save settings to Flash: %d", rc);
 125 |     } else {
 126 |         LOG_INF("Settings confirmed saved to Flash");
 127 |     }
 128 |     return rc;
 129 | }
 130 | 
```

**Co robi ten fragment jako całość:** Inicjalizacja oraz pełna synchronizacja konfiguracji z pamięcią Flash NVS.

- **Linie 56–71 (init):** Zeruje strukturę, kopiuje HAL, inicjalizuje wszystkie 4 podmoduły core i ustawia `prev_state` = `STATE_INIT`.
- **Linie 73–101 (`load_settings`):** Wczytuje z Flasha i odtwarza wszystkie ustawienia wentylatora (tryb, PID, moc ręczną) i zaworu purge, logując podsumowanie.
- **Linie 103–129 (`save_settings`):** Pakuje 11 pól konfiguracji, wywołuje hal.`storage_save(&cfg)`, loguje sukces lub kod błędu (np. `-EIO`) i oddaje rc.

#### `src/core/fccu_controller.c` (linie 131–165): fccu_controller_start() — sekwencja rozruchowa

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 131–165)

```c
 131 | void fccu_controller_start(fccu_controller_t *ctrl, uint32_t boot_ms) {
 132 |     if (ctrl == NULL) {
 133 |         return;
 134 |     }
 135 | 
 136 |     if (ctrl->hal.sensors_read_all != NULL) {
 137 |         ctrl->hal.sensors_read_all(&ctrl->sensors_data);
 138 |     }
 139 | 
 140 |     fccu_state_t boot_state = fccu_state_step(&ctrl->state_ctx, boot_ms);
 141 | 
 142 |     if (boot_state == STATE_RUNNING) {
 143 |         uint8_t temp_c = 0U;
 144 |         bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
 145 |         fccu_valves_sync_purge_timer(&ctrl->valves_ctx, boot_ms);
 146 |         fccu_fan_resume(&ctrl->fan_ctx);
 147 |         fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
 148 |         if (ctrl->hal.set_fan_duty != NULL) {
 149 |             ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
 150 |         }
 151 |     } else {
 152 |         if (ctrl->hal.emergency_stop != NULL) {
 153 |             ctrl->hal.emergency_stop();
 154 |         }
 155 |     }
 156 | 
 157 |     hal_send_state(ctrl);
 158 | 
 159 |     ctrl->prev_state          = boot_state;
 160 |     ctrl->last_10ms_tick_ms   = boot_ms;
 161 |     ctrl->last_50ms_tick_ms   = boot_ms;
 162 |     ctrl->last_100ms_tick_ms  = boot_ms;
 163 |     ctrl->last_1000ms_tick_ms = boot_ms;
 164 | }
 165 | 
```

**Co robi ten fragment jako całość:** Wykonywana raz po starcie sprzętu i wczytaniu Flasha.

- **Linie 136–140 (`sensors_read_all` + `fccu_state_step`):** Robi pierwszy pełny odczyt czujników i ustala stan startowy.
- **Linie 142–164 (RUNNING vs `emergency_stop` + zegary):** W RUNNING wznawia wentylator (np. 30% z Flasha) i synchronizuje timer purge; inaczej woła `emergency_stop()`. Wysyła pierwszą ramkę `0x500` i zeruje 4 liczniki ticków do `boot_ms`.

#### `src/core/fccu_controller.c` (linie 166–270): fccu_controller_handle_event() — obsługa wszystkich 9 zdarzeń

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 166–270)

```c
 166 | void fccu_controller_handle_event(fccu_controller_t *ctrl, const fccu_event_t *evt) {
 167 |     if (ctrl == NULL || evt == NULL) {
 168 |         return;
 169 |     }
 170 | 
 171 |     switch (evt->type) {
 172 |         case FCCU_EVT_CAN_SYSTEM_ENABLE:
 173 |             fccu_state_set_enable(&ctrl->state_ctx, evt->data.u8_val, evt->timestamp_ms);
 174 |             break;
 175 | 
 176 |         case FCCU_EVT_CAN_MAIN_VALVE: {
 177 |             fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
 178 |             uint8_t prev_main = ctrl->valves_ctx.main_valve;
 179 |             fccu_valves_set_main(&ctrl->valves_ctx, evt->data.u8_val);
 180 |             if (prev_main == 0U && ctrl->valves_ctx.main_valve == 1U) {
 181 |                 fccu_valves_sync_purge_timer(&ctrl->valves_ctx, evt->timestamp_ms);
 182 |             }
 183 |             if (ctrl->state_ctx.state == STATE_RUNNING) {
 184 |                 if (ctrl->hal.set_main_valve != NULL) {
 185 |                     ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
 186 |                 }
 187 |                 hal_send_state(ctrl);
 188 |             }
 189 |             break;
 190 |         }
 191 | 
 192 |         case FCCU_EVT_CAN_MANUAL_PURGE:
 193 |             fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
 194 |             trigger_purge(ctrl, evt->timestamp_ms);
 195 |             break;
 196 | 
 197 |         case FCCU_EVT_CAN_FAN_CMD:
 198 |             fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
 199 |             fccu_fan_set_manual_duty(&ctrl->fan_ctx, evt->data.fan_cmd.on, evt->data.fan_cmd.duty);
 200 |             (void)fccu_controller_save_settings(ctrl);
 201 |             if (ctrl->state_ctx.state == STATE_RUNNING) {
 202 |                 if (ctrl->hal.set_fan_duty != NULL) {
 203 |                     ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
 204 |                 }
 205 |                 hal_send_state(ctrl);
 206 |             }
 207 |             break;
 208 | 
 209 |         case FCCU_EVT_CAN_FAN_SETTINGS:
 210 |             fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
 211 |             fccu_fan_set_settings(&ctrl->fan_ctx,
 212 |                                   evt->data.fan_settings.mode,
 213 |                                   evt->data.fan_settings.p_gain,
 214 |                                   evt->data.fan_settings.i_gain,
 215 |                                   evt->data.fan_settings.d_gain);
 216 |             (void)fccu_controller_save_settings(ctrl);
 217 |             if (ctrl->state_ctx.state == STATE_RUNNING) {
 218 |                 uint8_t temp_c = 0U;
 219 |                 bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
 220 |                 fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
 221 |                 if (ctrl->hal.set_fan_duty != NULL) {
 222 |                     ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
 223 |                 }
 224 |                 hal_send_state(ctrl);
 225 |             }
 226 |             break;
 227 | 
 228 |         case FCCU_EVT_CAN_VALVE_SETTINGS:
 229 |             fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
 230 |             fccu_valves_set_settings(&ctrl->valves_ctx,
 231 |                                      evt->data.valve_settings.interval_s,
 232 |                                      evt->data.valve_settings.duration_ms,
 233 |                                      (evt->data.valve_settings.has_voltage_cfg != 0U),
 234 |                                      evt->data.valve_settings.mode,
 235 |                                      evt->data.valve_settings.voltage_threshold_mv,
 236 |                                      evt->data.valve_settings.voltage_cooldown_s);
 237 |             (void)fccu_controller_save_settings(ctrl);
 238 |             break;
 239 | 
 240 |         case FCCU_EVT_BTN_SINGLE_CLICK:
 241 |             if (ctrl->state_ctx.state == STATE_RUNNING) {
 242 |                 uint8_t prev_main = ctrl->valves_ctx.main_valve;
 243 |                 fccu_valves_toggle_main(&ctrl->valves_ctx);
 244 |                 if (prev_main == 0U && ctrl->valves_ctx.main_valve == 1U) {
 245 |                     fccu_valves_sync_purge_timer(&ctrl->valves_ctx, evt->timestamp_ms);
 246 |                 }
 247 |                 if (ctrl->hal.set_main_valve != NULL) {
 248 |                     ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
 249 |                 }
 250 |                 hal_send_state(ctrl);
 251 |             }
 252 |             break;
 253 | 
 254 |         case FCCU_EVT_BTN_DOUBLE_CLICK:
 255 |             trigger_purge(ctrl, evt->timestamp_ms);
 256 |             break;
 257 | 
 258 |         case FCCU_EVT_PURGE_TIMEOUT:
 259 |             fccu_valves_close_purge(&ctrl->valves_ctx);
 260 |             if (ctrl->hal.set_purge_valve != NULL) {
 261 |                 ctrl->hal.set_purge_valve(0U);
 262 |             }
 263 |             hal_send_state(ctrl);
 264 |             break;
 265 | 
 266 |         default:
 267 |             break;
 268 |     }
 269 | }
 270 | 
```

**Co robi ten fragment jako całość:** Reaguje na każdą ramkę CAN, kliknięcie przycisku i koniec czasu przedmuchu.

- **Linie 172–195 (`0x510`, `0x511`, `0x512`):** Enable ustawia maszynę stanów; Main Valve synchronizuje timer purge tylko na zboczu 0->1 i przełącza zawór w RUNNING; Manual Purge woła `trigger_purge`.
- **Linie 197–238 (`0x513`, `0x520`, `0x521`):** Każda zmiana wentylatora lub ustawień purge odświeża watchdog CAN, aktualizuje logikę, ZAPISUJE DO FLASHA i (dla wentylatora w RUNNING) natychmiast zmienia PWM.
- **Linie 240–264 (przycisk i `PURGE_TIMEOUT`):** Single click przełącza zawór główny; Double click robi purge; `PURGE_TIMEOUT` zamyka zawór przedmuchowy w logice, na sprzęcie i na CAN.

#### `src/core/fccu_controller.c` (linie 271–288): fccu_controller_process_crit_flags() — obsługa flag awaryjnych

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 271–288)

```c
 271 | void fccu_controller_process_crit_flags(fccu_controller_t *ctrl, atomic_t *crit_flags, uint32_t now_ms) {
 272 |     if (ctrl == NULL || crit_flags == NULL) {
 273 |         return;
 274 |     }
 275 | 
 276 |     if (atomic_test_and_clear_bit(crit_flags, FCCU_CRIT_STOP_BIT)) {
 277 |         fccu_state_set_enable(&ctrl->state_ctx, 0U, now_ms);
 278 |     }
 279 | 
 280 |     if (atomic_test_and_clear_bit(crit_flags, FCCU_CRIT_PURGE_DONE_BIT)) {
 281 |         fccu_valves_close_purge(&ctrl->valves_ctx);
 282 |         if (ctrl->hal.set_purge_valve != NULL) {
 283 |             ctrl->hal.set_purge_valve(0U);
 284 |         }
 285 |         hal_send_state(ctrl);
 286 |     }
 287 | }
 288 | 
```

**Co robi ten fragment jako całość:** Gwarantuje wykonanie STOP i zamknięcie purge nawet przy przepełnionej kolejce.

- **Linie 276–286 (STOP_BIT i `PURGE_DONE_BIT`):** Atomowo testuje i czyści bity; wykonuje odpowiednio natychmiastowe zatrzymanie (enable=0) lub zamknięcie zaworu przedmuchowego.

#### `src/core/fccu_controller.c` (linie 289–353): fccu_controller_tick() cz. 1: failsafe 3000 ms, zmiana stanu i auto-purge

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 289–353)

```c
 289 | void fccu_controller_tick(fccu_controller_t *ctrl, uint32_t now_ms) {
 290 |     if (ctrl == NULL) {
 291 |         return;
 292 |     }
 293 | 
 294 |     fccu_state_t curr_state = fccu_state_step(&ctrl->state_ctx, now_ms);
 295 | 
 296 | #if FCCU_ENABLE_CAN_FAILSAFE
 297 |     if (fccu_state_check_failsafe(&ctrl->state_ctx, now_ms)) {
 298 |         LOG_WRN("CAN failsafe triggered (%u ms timeout) -> STOPPED", FCCU_CAN_TIMEOUT_MS);
 299 |         curr_state = ctrl->state_ctx.state;
 300 |     }
 301 | #endif
 302 | 
 303 |     /* 1. Reakcja na zmianę stanu */
 304 |     if (ctrl->prev_state != curr_state) {
 305 |         if (curr_state == STATE_RUNNING) {
 306 |             uint8_t temp_c = 0U;
 307 |             bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
 308 |             fccu_valves_sync_purge_timer(&ctrl->valves_ctx, now_ms);
 309 |             fccu_fan_resume(&ctrl->fan_ctx);
 310 |             fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
 311 |             if (ctrl->hal.set_fan_duty != NULL) {
 312 |                 ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
 313 |             }
 314 |         } else {
 315 |             fccu_valves_reset_outputs(&ctrl->valves_ctx);
 316 |             fccu_fan_stop(&ctrl->fan_ctx);
 317 |             if (ctrl->hal.emergency_stop != NULL) {
 318 |                 ctrl->hal.emergency_stop();
 319 |             }
 320 |         }
 321 |         hal_send_state(ctrl);
 322 |         ctrl->last_10ms_tick_ms = now_ms;
 323 |         ctrl->prev_state = curr_state;
 324 |     }
 325 | 
 326 |     /* 2. Wykonanie wyjść zależnie od stanu */
 327 |     if (curr_state == STATE_STOPPED || curr_state == STATE_INIT) {
 328 |         fccu_valves_reset_outputs(&ctrl->valves_ctx);
 329 |         fccu_fan_stop(&ctrl->fan_ctx);
 330 |         if (ctrl->hal.emergency_stop != NULL) {
 331 |             ctrl->hal.emergency_stop();
 332 |         }
 333 |     } else if (curr_state == STATE_RUNNING) {
 334 |         if (ctrl->hal.set_main_valve != NULL) {
 335 |             ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
 336 |         }
 337 | 
 338 |         int32_t mcu_fc_v_mv = 0;
 339 |         bool mcu_fc_v_valid = (ctrl->hal.can_get_mcu_fc_voltage_mv != NULL)
 340 |                               ? ctrl->hal.can_get_mcu_fc_voltage_mv(&mcu_fc_v_mv, now_ms)
 341 |                               : false;
 342 | 
 343 |         if (fccu_valves_check_auto_purge(&ctrl->valves_ctx, true, now_ms, mcu_fc_v_valid, mcu_fc_v_mv)) {
 344 |             if (ctrl->hal.set_purge_valve != NULL) {
 345 |                 ctrl->hal.set_purge_valve(1U);
 346 |             }
 347 |             if (ctrl->hal.schedule_purge_close != NULL) {
 348 |                 ctrl->hal.schedule_purge_close(ctrl->valves_ctx.purge_duration_ms);
 349 |             }
 350 |             hal_send_state(ctrl);
 351 |         }
 352 |     }
 353 | 
```

**Co robi ten fragment jako całość:** Egzekwuje bezpieczeństwo i automatyczny przedmuch w każdym obrocie pętli.

- **Linie 294–301 (`state_step` + CAN failsafe):** Wykrywa 3000 ms ciszy na CAN w RUNNING → loguje ostrzeżenie i przełącza na `STATE_STOPPED`.
- **Linie 303–324 (reakcja na zmianę stanu):** Wejście w RUNNING wznawia wentylator; wyjście do STOPPED/INIT natychmiast resetuje zawory, zatrzymuje wentylator i woła `emergency_stop()`. Zawsze wysyła `0x500`.
- **Linie 326–352 (wyjścia i auto-purge):** W STOPPED/INIT ciągle wymusza `emergency_stop()`; w RUNNING utrzymuje zawór główny, pobiera napięcie MCU `0x104` i sprawdza `fccu_valves_check_auto_purge()`.

#### `src/core/fccu_controller.c` (linie 354–438): fccu_controller_tick() cz. 2: harmonogram 10 / 100 / 50 / 1000 ms i telemetria

**Kod źródłowy:** `src/core/fccu_controller.c` (linie 354–438)

```c
 354 |     /* 3. Co 10 ms (100 Hz): wysyłka stanu FCCU (0x500) */
 355 |     if ((now_ms - ctrl->last_10ms_tick_ms) >= FCCU_STATE_TX_PERIOD_MS) {
 356 |         ctrl->last_10ms_tick_ms += FCCU_STATE_TX_PERIOD_MS;
 357 |         if ((now_ms - ctrl->last_10ms_tick_ms) >= FCCU_STATE_TX_PERIOD_MS) {
 358 |             ctrl->last_10ms_tick_ms = now_ms;
 359 |         }
 360 |         hal_send_state(ctrl);
 361 |     }
 362 | 
 363 |     /* 4. Co 100 ms (10 Hz): pomiar temperatury termistora ogniwa (przed krokiem wentylatora) */
 364 |     if ((now_ms - ctrl->last_100ms_tick_ms) >= FCCU_TEMP_READ_PERIOD_MS) {
 365 |         ctrl->last_100ms_tick_ms += FCCU_TEMP_READ_PERIOD_MS;
 366 |         if ((now_ms - ctrl->last_100ms_tick_ms) >= FCCU_TEMP_READ_PERIOD_MS) {
 367 |             ctrl->last_100ms_tick_ms = now_ms;
 368 |         }
 369 |         if (ctrl->hal.sensors_read_temp != NULL) {
 370 |             ctrl->hal.sensors_read_temp(&ctrl->sensors_data);
 371 |         }
 372 |     }
 373 | 
 374 |     /* 5. Co 50 ms (20 Hz): przeliczenie sterowania wentylatorem na najświeższym pomiarze */
 375 |     if ((now_ms - ctrl->last_50ms_tick_ms) >= FCCU_FAN_STEP_PERIOD_MS) {
 376 |         ctrl->last_50ms_tick_ms += FCCU_FAN_STEP_PERIOD_MS;
 377 |         if ((now_ms - ctrl->last_50ms_tick_ms) >= FCCU_FAN_STEP_PERIOD_MS) {
 378 |             ctrl->last_50ms_tick_ms = now_ms;
 379 |         }
 380 |         if (curr_state == STATE_RUNNING) {
 381 |             uint8_t temp_c = 0U;
 382 |             bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
 383 |             fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
 384 |             if (ctrl->hal.set_fan_duty != NULL) {
 385 |                 ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
 386 |             }
 387 |         }
 388 |     }
 389 | 
 390 |     /* 6. Co 1000 ms (1 Hz): BME280, dodatkowe ADC, objętość H2 i pozostała telemetria CAN */
 391 |     if ((now_ms - ctrl->last_1000ms_tick_ms) >= FCCU_SLOW_TELEMETRY_PERIOD_MS) {
 392 |         ctrl->last_1000ms_tick_ms += FCCU_SLOW_TELEMETRY_PERIOD_MS;
 393 |         if ((now_ms - ctrl->last_1000ms_tick_ms) >= FCCU_SLOW_TELEMETRY_PERIOD_MS) {
 394 |             ctrl->last_1000ms_tick_ms = now_ms;
 395 |         }
 396 | 
 397 |         if (ctrl->hal.sensors_read_slow != NULL) {
 398 |             ctrl->hal.sensors_read_slow(&ctrl->sensors_data);
 399 |         }
 400 | 
 401 | #if FCCU_USE_FC_TEMP
 402 |         if (ctrl->sensors_data.fc_temp_valid) {
 403 |             LOG_INF("FC temp: %d mV -> %d.%02d C",
 404 |                     ctrl->sensors_data.fc_temp_mv,
 405 |                     ctrl->sensors_data.fc_temp_x100 / 100,
 406 |                     (ctrl->sensors_data.fc_temp_x100 < 0 ? -ctrl->sensors_data.fc_temp_x100 : ctrl->sensors_data.fc_temp_x100) % 100);
 407 |         } else {
 408 |             LOG_WRN("FC temp invalid (adc=%d mV)", ctrl->sensors_data.fc_temp_mv);
 409 |         }
 410 | #endif
 411 | 
 412 |         fccu_flow_snapshot_t flow_snap = {0};
 413 |         if (ctrl->hal.sensors_get_flow_snapshot != NULL) {
 414 |             ctrl->hal.sensors_get_flow_snapshot(&flow_snap);
 415 |         }
 416 |         fccu_flow_update_fast(&ctrl->flow_ctx, flow_snap.effective_period_us, flow_snap.total_pulses);
 417 | 
 418 |         if (ctrl->hal.can_send_telemetry != NULL) {
 419 |             fccu_telemetry_t tel = {
 420 |                     .state                 = curr_state,
 421 |                     .main_valve            = ctrl->valves_ctx.main_valve,
 422 |                     .purge_valve           = ctrl->valves_ctx.purge_valve,
 423 |                     .fan_state             = ctrl->fan_ctx.state,
 424 |                     .fan_duty              = ctrl->fan_ctx.duty,
 425 |                     .total_volume_x1000    = ctrl->flow_ctx.total_volume_x1000,
 426 |                     .lp_pressure_x100      = calc_pressure_x100(ctrl->sensors_data.lp_pressure_mv, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100),
 427 |                     .hp_pressure_x100      = calc_pressure_x100(ctrl->sensors_data.hp_pressure_mv, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100),
 428 |                     .fc_voltage_x100       = calc_fc_voltage_x100(ctrl->sensors_data.fc_voltage_mv),
 429 |                     .fc_current_x100       = calc_fc_current_x100(ctrl->sensors_data.fc_current_mv),
 430 |                     .fc_temp_x100          = ctrl->sensors_data.fc_temp_x100,
 431 |                     .ambient_temp_x100     = ctrl->sensors_data.ambient_temp_x100,
 432 |                     .ambient_humidity_x100 = ctrl->sensors_data.ambient_humidity_x100,
 433 |                     .ambient_pressure_x100 = ctrl->sensors_data.ambient_pressure_x100
 434 |             };
 435 |             ctrl->hal.can_send_telemetry(&tel);
 436 |         }
 437 |     }
 438 | }
```

**Co robi ten fragment jako całość:** Cztery niezależne zadania cykliczne bez dryfu czasowego.

- **Linie 354–361 (co 10 ms = 100 Hz):** Wysyła cykliczną ramkę stanu `0x500`.
- **Linie 363–372 (co 100 ms = 10 Hz):** Czyta temperaturę termistora NTC (celowo PRZED krokiem wentylatora!).
- **Linie 374–388 (co 50 ms = 20 Hz):** Przelicza krok wentylatora na najświeższej temperaturze i ustawia PWM.
- **Linie 390–437 (co 1000 ms = 1 Hz):** Czyta wolne czujniki (BME280/ADC), loguje temperaturę FC bez `float` (lub ostrzeżenie o błędzie NTC), aktualizuje sumaryczną objętość H2, przelicza miliwolty przez `fccu_scaling.h` i wysyła pełną telemetrię przez hal.`can_send_telemetry()`.

---

## Część VI. Ręce i zmysły sterownika — warstwa sprzętowa src/bsp/ (12 plików — linijka po linijce)

Katalog `src/bsp`/ (Board Support Package — pakiet wsparcia płytki) to jedyna warstwa, która rozmawia bezpośrednio z fizycznymi nóżkami ESP32-S3, timerami, przetwornikami ADC, magistralą I2C, pamięcią Flash NVS i watchdogiem. Znajdziesz tu 6 par plików (`.h` + `.c`) — łącznie 12 plików omówionych od pierwszej do ostatniej linijki.

---

### Plik `src/bsp/fccu_actuators.h` — Menu elementów wykonawczych (zawory i PWM wentylatora) (18 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_actuators.h`
>
> - **Po co ten plik istnieje:** Udostępnia 7 funkcji sterujących fizycznymi wyjściami mocy: cewką zaworu głównego, cewką zaworu purge, timerem zamykania purge, PWM wentylatora oraz awaryjnym odcięciem wszystkiego.
> - **Dlaczego napisano go właśnie tak:** Ukrywa szczegóły sterowników GPIO i LEDC Zephyra za prostymi, zrozumiałymi nazwami funkcji.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** `src/main.c` nie mógłby podpiąć wyjść mocy do tablicy `board_hal`.

#### `src/bsp/fccu_actuators.h` (linie 1–18): Deklaracje 7 funkcji sterujących wyjściami mocy

**Kod źródłowy:** `src/bsp/fccu_actuators.h` (linie 1–18)

```c
   1 | //
   2 | // Created by pawel on 19/11/2026.
   3 | //
   4 | 
   5 | #ifndef INZYNIERKA_FCCU_ACTUATORS_H
   6 | #define INZYNIERKA_FCCU_ACTUATORS_H
   7 | 
   8 | #include <stdint.h>
   9 | 
  10 | int  fccu_actuators_init(void);
  11 | void fccu_actuators_set_main_valve(uint8_t state);
  12 | void fccu_actuators_set_purge_valve(uint8_t state);
  13 | void fccu_actuators_schedule_purge_close(uint16_t duration_ms);
  14 | void fccu_actuators_cancel_purge_close(void);
  15 | void fccu_actuators_set_fan_duty(uint8_t duty_percent);
  16 | void fccu_actuators_emergency_stop(void);
  17 | 
  18 | #endif //INZYNIERKA_FCCU_ACTUATORS_H
```

**Co robi ten fragment jako całość:** Interfejs między kontrolerem a tranzystorami mocy płytki `fccu_v2`.

- **Linie 5–8 (`#ifndef`, `#define`, `#include <stdint.h>`):** Strażnik nagłówka i standardowe typy całkowite.
- **Linia 10 (`fccu_actuators_init`):** Sprawdza gotowość GPIO i PWM oraz bezpiecznie wyłącza wszystkie wyjścia przy starcie.
- **Linie 11–12 (`set_main_valve`, `set_purge_valve`):** Fizycznie włącza (1) lub wyłącza (0) prąd na cewkach obu zaworów wodoru.
- **Linie 13–14 (`schedule_purge_close`, `cancel_purge_close`):** Ustawia lub anuluje nieblokujący timer zamykający zawór przedmuchowy po zadanym czasie [ms].
- **Linia 15 (`set_fan_duty`):** Ustawia wypełnienie sygnału PWM wentylatora w zakresie 0–100%.
- **Linia 16 (`emergency_stop`):** Natychmiast anuluje timer purge, zamyka oba zawory i zeruje PWM wentylatora.

---

### Plik `src/bsp/fccu_actuators.c` — Sterowanie fizycznymi zaworami, PWM 25 kHz i nieblokującym timerem purge (68 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_actuators.c`
>
> - **Po co ten plik istnieje:** Pobiera piny zaworów i kanał PWM z Devicetree, przelicza procent mocy wentylatora na nanosekundy impulsu oraz realizuje samoczynne zamykanie zaworu przedmuchowego w tle (`k_work_delayable`).
> - **Dlaczego napisano go właśnie tak:** Zamiast zatrzymywać procesor funkcją `k_msleep(100)`, używamy `k_work_delayable`: po dokładnie `duration_ms` wątek systemowy Zephyra sam zamyka fizyczny pin purge (natychmiastowe bezpieczeństwo!) i wrzuca zdarzenie `FCCU_EVT_PURGE_TIMEOUT` do kolejki.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Zawory i wentylator w ogóle by nie reagowały na polecenia sterownika.

#### `src/bsp/fccu_actuators.c` (linie 1–25): Pobranie pinów z Devicetree i obsługa końca czasu purge (purge_close_work_handler)

**Kod źródłowy:** `src/bsp/fccu_actuators.c` (linie 1–25)

```c
   1 | #include "fccu_actuators.h"
   2 | #include "fccu_events.h"
   3 | #include "fccu_fan.h"
   4 | 
   5 | #include <zephyr/kernel.h>
   6 | #include <zephyr/drivers/gpio.h>
   7 | #include <zephyr/drivers/pwm.h>
   8 | 
   9 | static const struct gpio_dt_spec main_valve_pin  = GPIO_DT_SPEC_GET(DT_NODELABEL(main_valve0), gpios);
  10 | static const struct gpio_dt_spec purge_valve_pin = GPIO_DT_SPEC_GET(DT_NODELABEL(purge_valve0), gpios);
  11 | static const struct pwm_dt_spec  fan_pwm         = PWM_DT_SPEC_GET(DT_NODELABEL(fan_pwm0));
  12 | 
  13 | static struct k_work_delayable purge_close_work;
  14 | 
  15 | static void purge_close_work_handler(struct k_work *work) {
  16 |     ARG_UNUSED(work);
  17 |     gpio_pin_set_dt(&purge_valve_pin, 0);
  18 | 
  19 |     fccu_event_t evt = {
  20 |             .type         = FCCU_EVT_PURGE_TIMEOUT,
  21 |             .timestamp_ms = k_uptime_get_32()
  22 |     };
  23 |     (void)fccu_event_post(&evt);
  24 | }
  25 | 
```

**Co robi ten fragment jako całość:** Wiąże kod C z etykietami z `fccu_v2_procpu.dts` i definiuje akcję wykonywaną dokładnie w chwili zakończenia przedmuchu.

- **Linie 1–7 (#include ...):** Nagłówki własne, zdarzenia, clamp z `fccu_fan.h` oraz sterowniki GPIO i PWM Zephyra.
- **Linie 9–11 (`GPIO_DT_SPEC_GET` / PWM_DT_SPEC_GET):** Pobierają ze skompilowanego Devicetree: pin zaworu głównego (`main_valve0` = `GPIO46`), zaworu purge (`purge_valve0` = `GPIO45`) oraz kanał PWM wentylatora (`fan_pwm0` = `GPIO37`, okres 40 000 ns = 25 kHz).
- **Linia 13 (`static` `struct` `k_work_delayable` `purge_close_work`):** Prywatny „budzik z zadaniem” Zephyra dla zamknięcia zaworu przedmuchowego.
- **Linie 15–24 (`purge_close_work_handler`):** Wykonuje się automatycznie po upływie `purge_duration_ms`! NAJPIERW natychmiast odcina napięcie fizycznego pinu zaworu (`gpio_pin_set_dt(&purge_valve_pin, 0)` — nawet gdyby kolejka była zajęta, zawór już jest fizycznie zamknięty!), a następnie wysyła zdarzenie `FCCU_EVT_PURGE_TIMEOUT` przez `fccu_event_post()` (co w razie pełnej kolejki zapali bit krytyczny `FCCU_CRIT_PURGE_DONE_BIT`).

#### `src/bsp/fccu_actuators.c` (linie 26–68): Inicjalizacja, sterowanie zaworami, PWM i emergency_stop()

**Kod źródłowy:** `src/bsp/fccu_actuators.c` (linie 26–68)

```c
  26 | int fccu_actuators_init(void) {
  27 |     if (!gpio_is_ready_dt(&main_valve_pin) ||
  28 |         !gpio_is_ready_dt(&purge_valve_pin) ||
  29 |         !pwm_is_ready_dt(&fan_pwm)) {
  30 |         return -ENODEV;
  31 |     }
  32 | 
  33 |     gpio_pin_configure_dt(&main_valve_pin, GPIO_OUTPUT_INACTIVE);
  34 |     gpio_pin_configure_dt(&purge_valve_pin, GPIO_OUTPUT_INACTIVE);
  35 |     k_work_init_delayable(&purge_close_work, purge_close_work_handler);
  36 | 
  37 |     fccu_actuators_set_fan_duty(0U);
  38 |     return 0;
  39 | }
  40 | 
  41 | void fccu_actuators_set_main_valve(uint8_t state) {
  42 |     gpio_pin_set_dt(&main_valve_pin, state ? 1 : 0);
  43 | }
  44 | 
  45 | void fccu_actuators_set_purge_valve(uint8_t state) {
  46 |     gpio_pin_set_dt(&purge_valve_pin, state ? 1 : 0);
  47 | }
  48 | 
  49 | void fccu_actuators_schedule_purge_close(uint16_t duration_ms) {
  50 |     k_work_reschedule(&purge_close_work, K_MSEC(duration_ms));
  51 | }
  52 | 
  53 | void fccu_actuators_cancel_purge_close(void) {
  54 |     k_work_cancel_delayable(&purge_close_work);
  55 | }
  56 | 
  57 | void fccu_actuators_set_fan_duty(uint8_t duty_percent) {
  58 |     uint8_t clamped = fccu_fan_clamp_duty(duty_percent);
  59 |     uint32_t pulse_ns = (uint32_t)(((uint64_t)fan_pwm.period * clamped) / 100U);
  60 |     pwm_set_pulse_dt(&fan_pwm, pulse_ns);
  61 | }
  62 | 
  63 | void fccu_actuators_emergency_stop(void) {
  64 |     fccu_actuators_cancel_purge_close();
  65 |     fccu_actuators_set_main_valve(0U);
  66 |     fccu_actuators_set_purge_valve(0U);
  67 |     fccu_actuators_set_fan_duty(0U);
  68 | }
```

**Co robi ten fragment jako całość:** Wszystkie 7 funkcji publicznych modułu wyjść.

- **Linie 26–39 (`fccu_actuators_init`):** Sprawdza gotowość obu pinów GPIO i kontrolera PWM (błąd → `-ENODEV`). Konfiguruje oba zawory jako wyjścia w stanie NIEAKTYWNYM (`GPIO_OUTPUT_INACTIVE` = zamknięte od ułamka milisekundy startu!), rejestruje budzik `k_work_init_delayable` i zeruje PWM wentylatora na 0%.
- **Linie 41–47 (`set_main_valve`, `set_purge_valve`):** Wystawia 1 lub 0 na fizycznych nóżkach tranzystorów zaworów.
- **Linie 49–55 (`schedule_purge_close`, `cancel_purge_close`):** `k_work_reschedule` ustawia (lub przesuwa) budzik na dokładnie `duration_ms`; `k_work_cancel_delayable` anuluje go przy awaryjnym zatrzymaniu.
- **Linie 57–61 (`set_fan_duty`):** Przycina procent przez `fccu_fan_clamp_duty` (maks. 100%), po czym wylicza długość impulsu w nanosekundach na 64-bitowym `uint64_t`: (40000 ns × procent) / 100 (np. 30% → 12 000 ns) i wysyła do sprzętowego generatora LEDC0.
- **Linie 63–68 (`emergency_stop`):** Funkcja ratunkowa: anuluje wiszący timer purge, zamyka oba zawory (`0U`) i zeruje wentylator (`0U`).

---

### Plik `src/bsp/fccu_button.h` — Menu obsługi przycisku na płytce (10 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_button.h`
>
> - **Po co ten plik istnieje:** Udostępnia jedną funkcję inicjalizującą przerwanie przycisku na płytce (`fccu_button_init`).
> - **Dlaczego napisano go właśnie tak:** Cała obsługa kliknięć dzieje się w tle (przerwanie + workqueue) i wysyła gotowe zdarzenia SINGLE/DOUBLE_CLICK do kolejki `fccu_event_q` — `main.c` nie musi niczego odpytywać w pętli!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Przycisk serwisowy na płytce przestałby działać.

#### `src/bsp/fccu_button.h` (linie 1–10): Deklaracja fccu_button_init()

**Kod źródłowy:** `src/bsp/fccu_button.h` (linie 1–10)

```c
   1 | //
   2 | // Created by pawel on 19/11/2026.
   3 | //
   4 | 
   5 | #ifndef INZYNIERKA_FCCU_BUTTON_H
   6 | #define INZYNIERKA_FCCU_BUTTON_H
   7 | 
   8 | int fccu_button_init(void);
   9 | 
  10 | #endif //INZYNIERKA_FCCU_BUTTON_H
```

**Co robi ten fragment jako całość:** Minimalistyczny nagłówek modułu przycisku.

- **Linie 5–10 (`#ifndef`, int `fccu_button_init(void)`, `#endif`):** Jedyna funkcja publiczna potrzebna do uruchomienia obsługi przycisku.

---

### Plik `src/bsp/fccu_button.c` — Eliminacja drgań styków (debounce) oraz wykrywanie 1x i 2x kliknięcia (77 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_button.c`
>
> - **Po co ten plik istnieje:** Rozpoznaje pojedyncze kliknięcie przycisku (otwarcie/zamknięcie zaworu głównego) oraz szybkie podwójne kliknięcie (ręczny przedmuch) z pełną eliminacją drgań mechanicznych styków.
> - **Dlaczego napisano go właśnie tak:** Zamiast mierzyć czas bezpośrednio w przerwaniu (gdzie drgający metalowy styk potrafi wygenerować 20 fałszywych przerwań w 5 ms!), ISR jedynie przeładowuje 25-milisekundowy budzik `debounce_work`. Ponieważ oba handlery pracują w tym samym wątku System Workqueue, zmienna `click_count` nie ma żadnego wyścigu wątków!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Ręczne serwisowanie zaworów przyciskiem na płytce bez komputera byłoby niemożliwe.

#### `src/bsp/fccu_button.c` (linie 1–31): Konfiguracja pinu przycisku i handler czasu oczekiwania na drugie kliknięcie

**Kod źródłowy:** `src/bsp/fccu_button.c` (linie 1–31)

```c
   1 | #include "fccu_button.h"
   2 | #include "fccu_config.h"
   3 | #include "fccu_events.h"
   4 | 
   5 | #include <zephyr/kernel.h>
   6 | #include <zephyr/drivers/gpio.h>
   7 | 
   8 | static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_PATH(zephyr_user), button_onboard_gpios);
   9 | static struct gpio_callback button_cb_data;
  10 | 
  11 | static struct k_work_delayable debounce_work;
  12 | static struct k_work_delayable click_timeout_work;
  13 | 
  14 | /* Dostęp wyłącznie z wątku system workqueue (brak wyścigu między handlerami) */
  15 | static uint8_t click_count = 0U;
  16 | 
  17 | static void click_timeout_work_handler(struct k_work *work) {
  18 |     ARG_UNUSED(work);
  19 | 
  20 |     if (click_count == 1U) {
  21 |         click_count = 0U;
  22 |         fccu_event_t evt = {
  23 |                 .type         = FCCU_EVT_BTN_SINGLE_CLICK,
  24 |                 .timestamp_ms = k_uptime_get_32()
  25 |         };
  26 |         (void)fccu_event_post(&evt);
  27 |     } else {
  28 |         click_count = 0U;
  29 |     }
  30 | }
  31 | 
```

**Co robi ten fragment jako całość:** Pobiera pin przycisku z Devicetree i obsługuje sytuację, gdy użytkownik kliknął tylko RAZ.

- **Linie 8–12 (button, `button_cb_data`, dwa `k_work_delayable`):** Pobiera pin `button_onboard_gpios` (`GPIO1`, aktywny stanem niskim z pull-up) oraz rezerwuje dwa opóźnione zadania: `debounce_work` (25 ms) i `click_timeout_work` (400 ms).
- **Linia 15 (`static` `uint8_t` `click_count` = `0U`):** Licznik zatwierdzonych wciśnięć — dotykany WYŁĄCZNIE przez wątek System Workqueue (zero wyścigów).
- **Linie 17–30 (`click_timeout_work_handler`):** Uruchamia się 400 ms po pierwszym kliknięciu, jeśli NIE nastąpiło drugie. Zeruje `click_count` i wrzuca do kolejki zdarzenie `FCCU_EVT_BTN_SINGLE_CLICK`.

#### `src/bsp/fccu_button.c` (linie 32–77): Handler debounce (25 ms), przerwanie ISR oraz fccu_button_init()

**Kod źródłowy:** `src/bsp/fccu_button.c` (linie 32–77)

```c
  32 | static void debounce_work_handler(struct k_work *work) {
  33 |     ARG_UNUSED(work);
  34 | 
  35 |     /* Potwierdź, że przycisk nadal jest fizycznie wciśnięty (odrzuca drgania przy puszczeniu) */
  36 |     if (gpio_pin_get_dt(&button) <= 0) {
  37 |         return;
  38 |     }
  39 | 
  40 |     click_count++;
  41 | 
  42 |     if (click_count >= 2U) {
  43 |         (void)k_work_cancel_delayable(&click_timeout_work);
  44 |         click_count = 0U;
  45 | 
  46 |         fccu_event_t evt = {
  47 |                 .type         = FCCU_EVT_BTN_DOUBLE_CLICK,
  48 |                 .timestamp_ms = k_uptime_get_32()
  49 |         };
  50 |         (void)fccu_event_post(&evt);
  51 |     } else {
  52 |         (void)k_work_reschedule(&click_timeout_work, K_MSEC(FCCU_BUTTON_DOUBLE_CLICK_MS));
  53 |     }
  54 | }
  55 | 
  56 | static void button_pressed_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
  57 |     ARG_UNUSED(dev);
  58 |     ARG_UNUSED(cb);
  59 |     ARG_UNUSED(pins);
  60 | 
  61 |     (void)k_work_reschedule(&debounce_work, K_MSEC(FCCU_BUTTON_DEBOUNCE_MS));
  62 | }
  63 | 
  64 | int fccu_button_init(void) {
  65 |     if (!gpio_is_ready_dt(&button)) {
  66 |         return -ENODEV;
  67 |     }
  68 | 
  69 |     k_work_init_delayable(&debounce_work, debounce_work_handler);
  70 |     k_work_init_delayable(&click_timeout_work, click_timeout_work_handler);
  71 | 
  72 |     gpio_pin_configure_dt(&button, GPIO_INPUT | GPIO_PULL_UP);
  73 |     gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
  74 |     gpio_init_callback(&button_cb_data, button_pressed_isr, BIT(button.pin));
  75 |     gpio_add_callback(button.port, &button_cb_data);
  76 |     return 0;
  77 | }
```

**Co robi ten fragment jako całość:** Potwierdza prawdziwe wciśnięcie, odróżnia 1x od 2x kliknięcia i konfiguruje sprzętowe przerwanie GPIO.

- **Linie 32–54 (`debounce_work_handler`):** Uruchamia się 25 ms po ostatnim drgnięciu styku. Najpierw sprawdza `gpio_pin_get_dt(&button)` <= 0: jeśli przycisk został już puszczony (drgania przy odskoku!), ignoruje zdarzenie. Jeśli nadal jest wciśnięty — zwiększa `click_count`. Dla 2. kliknięcia (`click_count` >= 2) natychmiast anuluje `click_timeout_work`, zeruje licznik i wysyła `FCCU_EVT_BTN_DOUBLE_CLICK`! Dla 1. kliknięcia nastawia 400 ms okno `click_timeout_work`.
- **Linie 56–62 (`button_pressed_isr`):** Przerwanie sprzętowe (ISR) przy wciśnięciu przycisku: trwa mikrosekundy — tylko przeładowuje budzik `debounce_work` na 25 ms (`FCCU_BUTTON_DEBOUNCE_MS`).
- **Linie 64–77 (`fccu_button_init`):** Sprawdza gotowość GPIO, inicjalizuje oba budziki, konfiguruje pin jako wejście z podciągnięciem (`GPIO_INPUT` | `GPIO_PULL_UP`), włącza przerwanie na zbocze aktywne (`GPIO_INT_EDGE_TO_ACTIVE`) i rejestruje callback ISR.

---

### Plik `src/bsp/fccu_sensors.h` — Menu wszystkich czujników (NTC, ADC/ADS1015, BME280, przepływomierz H2) (39 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_sensors.h`
>
> - **Po co ten plik istnieje:** Definiuje dwie struktury wynikowe: `fccu_sensors_data_t` (wszystkie napięcia, temperatury, wilgotność, ciśnienie oraz flagi ważności valid) i `fccu_flow_snapshot_t` (okres i suma impulsów przepływu) oraz 7 funkcji dostępu.
> - **Dlaczego napisano go właśnie tak:** Rozdzielenie odczytu na szybki `read_temp` (co 100 ms) i wolny `read_slow` (co 1000 ms) pozwala często kontrolować temperaturę ogniwa bez blokowania pętli wolną magistralą I2C BME280.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler i wątek szybkiego przepływu nie znałyby formatu danych pomiarowych.

#### `src/bsp/fccu_sensors.h` (linie 1–39): Struktury pomiarowe fccu_sensors_data_t i fccu_flow_snapshot_t oraz 7 funkcji

**Kod źródłowy:** `src/bsp/fccu_sensors.h` (linie 1–39)

```c
   1 | //
   2 | // Created by pawel on 19/11/2026.
   3 | //
   4 | 
   5 | #ifndef INZYNIERKA_FCCU_SENSORS_H
   6 | #define INZYNIERKA_FCCU_SENSORS_H
   7 | 
   8 | #include <stdint.h>
   9 | #include <stdbool.h>
  10 | 
  11 | typedef struct {
  12 |     int32_t  lp_pressure_mv;
  13 |     int32_t  fc_voltage_mv;
  14 |     int32_t  sc_voltage_mv;
  15 |     int32_t  fc_current_mv;
  16 |     int32_t  hp_pressure_mv;
  17 |     int32_t  fc_temp_mv;            /* Surowe napięcie z ADC1_CH9 (GPIO10) [mV] */
  18 |     int16_t  fc_temp_x100;          /* Temperatura FC: degC * 100 (np. 3250 = 32.50 C) */
  19 |     bool     fc_temp_valid;         /* true = pomiar NTC w zakresie (0 < adc_mv < 3070) */
  20 |     int16_t  ambient_temp_x100;     /* degC * 100 (np. 2540 = 25.40 C) */
  21 |     uint16_t ambient_humidity_x100; /* % * 100 */
  22 |     uint16_t ambient_pressure_x100; /* hPa * 100 */
  23 |     bool     ambient_valid;         /* true = poprawny odczyt z BME280 */
  24 | } fccu_sensors_data_t;
  25 | 
  26 | typedef struct {
  27 |     uint32_t effective_period_us;   /* Okres między impulsami [us], 0 = brak przepływu */
  28 |     uint64_t total_pulses;          /* Narastająca liczba impulsów od startu/resetu */
  29 | } fccu_flow_snapshot_t;
  30 | 
  31 | int      fccu_sensors_init(void);
  32 | void     fccu_sensors_read_temp(fccu_sensors_data_t *out);
  33 | void     fccu_sensors_read_slow(fccu_sensors_data_t *out);
  34 | void     fccu_sensors_read_all(fccu_sensors_data_t *out);
  35 | uint32_t fccu_sensors_consume_flow_pulses(void);
  36 | void     fccu_sensors_get_flow_snapshot(fccu_flow_snapshot_t *out);
  37 | void     fccu_sensors_reset_flow_pulses(void);
  38 | 
  39 | #endif //INZYNIERKA_FCCU_SENSORS_H
```

**Co robi ten fragment jako całość:** Pełny interfejs warstwy pomiarowej.

- **Linie 11–24 (`fccu_sensors_data_t`):** 5 surowych napięć ADC w mV (LP, `FC_V`, SC_V, `FC_C`, HP), surowe napięcie i przeliczona temperatura ogniwa (`fc_temp_mv`, `fc_temp_x100`, flaga `fc_temp_valid`) oraz dane otoczenia z BME280 (`ambient_temp`/humidity/`pressure_x100` + flaga `ambient_valid`).
- **Linie 26–29 (`fccu_flow_snapshot_t`):** Spójna migawka z przerwania przepływomierza: `effective_period_us` (odstęp między impulsami w mikrosekundach, 0 = brak przepływu) oraz 64-bitowy licznik `total_pulses`.
- **Linie 31–37 (7 funkcji API):** init, `read_temp` (10 Hz), `read_slow` (1 Hz), `read_all` (start), `consume_flow_pulses`, `get_flow_snapshot` (100 Hz i 1 Hz), `reset_flow_pulses`.

---

### Plik `src/bsp/fccu_sensors.c` — Obsługa przerwania przepływomierza, ADC, ADS1015, termistora NTC i BME280 (285 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_sensors.c`
>
> - **Po co ten plik istnieje:** Zlicza impulsy przepływomierza z mikrosekundową dokładnością (`k_cycle_get_32`), filtruje drgania poniżej 1 ms, wykrywa adres BME280 (`0x76` lub `0x77`), czyta napięcia z wewnętrznego ADC ESP32-S3 i zewnętrznego ADS1015 oraz przelicza NTC przez `calc_fc_temp_x100()`.
> - **Dlaczego napisano go właśnie tak:** Wszystkie zmienne współdzielone z przerwaniem `flow_sensor_isr` są chronione krótkimi sekcjami krytycznymi `irq_lock`/`irq_unlock`, a w `get_flow_snapshot()` uwzględniamy też „starzenie się” ostatniego impulsu (`age_us` > `last_period_us`), dzięki czemu przepływ płynnie maleje do zera zamiast wisieć na starej wartości przez 1,5 sekundy!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Sterownik byłby całkowicie „ślepy” — nie znałby temperatury ogniwa, przepływu wodoru ani ciśnień.

#### `src/bsp/fccu_sensors.c` (linie 1–43): Nagłówki, definicje pinu przepływomierza, zmiennych ISR, BME280 i kanałów ADC

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 1–43)

```c
   1 | #include "bsp/fccu_sensors.h"
   2 | #include "core/fccu_scaling.h"
   3 | #include "fccu_config.h"
   4 | 
   5 | #include <stdbool.h>
   6 | #include <string.h>
   7 | #include <zephyr/irq.h>
   8 | #include <zephyr/kernel.h>
   9 | #include <zephyr/sys/atomic.h>
  10 | #include <zephyr/drivers/gpio.h>
  11 | #include <zephyr/logging/log.h>
  12 | #include <zephyr/drivers/sensor.h>
  13 | 
  14 | #if FCCU_USE_EXTRA_SENSORS || FCCU_USE_FC_TEMP
  15 | #include <zephyr/drivers/adc.h>
  16 | #endif
  17 | 
  18 | LOG_MODULE_REGISTER(fccu_sensors, LOG_LEVEL_INF);
  19 | 
  20 | static const struct gpio_dt_spec flow_sensor_pin = GPIO_DT_SPEC_GET(DT_NODELABEL(flow_meter_0), gpios);
  21 | static struct gpio_callback flow_cb_data;
  22 | static atomic_t pulse_count = ATOMIC_INIT(0);
  23 | 
  24 | static uint32_t flow_last_cyc = 0U;
  25 | static uint32_t flow_last_ms = 0U;
  26 | static uint32_t flow_last_period_us = 0U;
  27 | static uint64_t flow_total_pulses = 0ULL;
  28 | static bool     flow_has_prev = false;
  29 | 
  30 | #if FCCU_USE_BME280
  31 | static const struct device *const bme280_dev_76 = DEVICE_DT_GET_OR_NULL(DT_NODELABEL(bme280_76));
  32 | static const struct device *const bme280_dev_77 = DEVICE_DT_GET_OR_NULL(DT_NODELABEL(bme280_77));
  33 | static const struct device *bme280_dev = NULL;
  34 | #endif
  35 | 
  36 | #if FCCU_USE_EXTRA_SENSORS
  37 | static const struct adc_dt_spec adc_lp_pressure = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), lp_pressure);
  38 | static const struct adc_dt_spec adc_fc_voltage  = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), fc_voltage);
  39 | static const struct adc_dt_spec adc_sc_voltage  = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), sc_voltage);
  40 | static const struct adc_dt_spec adc_fc_current  = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), fc_current);
  41 | static const struct adc_dt_spec adc_hp_pressure = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), hp_pressure);
  42 | #endif /* FCCU_USE_EXTRA_SENSORS */
  43 | 
```

**Co robi ten fragment jako całość:** Deklaruje prywatne zmienne stanu modułu czujników i wiąże kanały z Devicetree.

- **Linie 1–17 (#include + LOG_MODULE_REGISTER):** Podłącza core/`fccu_scaling.h` (dla wspólnej funkcji `calc_fc_temp_x100`!), sterowniki GPIO, Sensor, warunkowo ADC oraz rejestruje logi '`fccu_sensors`'.
- **Linie 19–27 (`flow_sensor_pin` i zmienne ISR):** Pin `flow_meter_0` (`GPIO6`), atomowy `pulse_count` oraz 5 zmiennych śledzących czas poprzedniego impulsu (w cyklach CPU i ms), ostatni okres [us] oraz łączne 64-bitowe impulsy.
- **Linie 29–33 (`#if FCCU_USE_BME280`):** Pobiera wskaźniki do obu możliwych adresów czujnika BME280 (`0x76` i `0x77`) przez DEVICE_DT_GET_OR_NULL oraz wskaźnik `bme280_dev` na wykryty układ.
- **Linie 35–41 (`#if FCCU_USE_EXTRA_SENSORS`):** Pobiera 5 dodatkowych kanałów ADC po nazwach z węzła `zephyr,user` (`lp_pressure`, `fc_voltage`, `sc_voltage`, `fc_current`, `hp_pressure`).

#### `src/bsp/fccu_sensors.c` (linie 44–87): Pomocnicze funkcje ADC: setup_adc_channel() i read_adc_mv()

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 44–87)

```c
  44 | #if FCCU_USE_EXTRA_SENSORS || FCCU_USE_FC_TEMP
  45 | static int setup_adc_channel(const struct adc_dt_spec *spec) {
  46 |     if (!adc_is_ready_dt(spec)) {
  47 |         return -ENODEV;
  48 |     }
  49 |     return adc_channel_setup_dt(spec);
  50 | }
  51 | 
  52 | static int read_adc_mv(const struct adc_dt_spec *spec, int32_t *out_mv) {
  53 |     if (out_mv == NULL || !adc_is_ready_dt(spec)) {
  54 |         return -ENODEV;
  55 |     }
  56 | 
  57 |     int16_t raw = 0;
  58 |     struct adc_sequence seq = {
  59 |             .buffer      = &raw,
  60 |             .buffer_size = sizeof(raw)
  61 |     };
  62 | 
  63 |     int ret = adc_sequence_init_dt(spec, &seq);
  64 |     if (ret < 0) {
  65 |         return ret;
  66 |     }
  67 | 
  68 |     ret = adc_read_dt(spec, &seq);
  69 |     if (ret < 0) {
  70 |         return ret;
  71 |     }
  72 | 
  73 |     int32_t val_mv = (int32_t)raw;
  74 |     ret = adc_raw_to_millivolts_dt(spec, &val_mv);
  75 |     if (ret < 0) {
  76 |         return ret;
  77 |     }
  78 | 
  79 |     *out_mv = val_mv;
  80 |     return 0;
  81 | }
  82 | #endif /* FCCU_USE_EXTRA_SENSORS || FCCU_USE_FC_TEMP */
  83 | 
  84 | #if FCCU_USE_FC_TEMP
  85 | static const struct adc_dt_spec adc_fc_temp = ADC_DT_SPEC_GET_BY_NAME(DT_PATH(zephyr_user), temp_sensor);
  86 | #endif /* FCCU_USE_FC_TEMP */
  87 | 
```

**Co robi ten fragment jako całość:** Wspólny kod inicjalizacji i odczytu dowolnego kanału ADC (zarówno wbudowanego ESP32, jak i ADS1015) bezpośrednio w miliwoltach.

- **Linie 45–50 (`setup_adc_channel`):** Sprawdza gotowość przetwornika (`adc_is_ready_dt`) i konfiguruje dany kanał (wzmocnienie, rozdzielczość z `.dts`).
- **Linie 52–81 (`read_adc_mv`):** Tworzy bufor na 16-bitową próbkę raw, przygotowuje strukturę `adc_sequence`, wykonuje pomiar (`adc_read_dt`), a następnie zamienia surową liczbę (0..4095) na dokładne miliwolty (`adc_raw_to_millivolts_dt`) uwzględniając kalibrację i tłumienie z Devicetree!
- **Linie 84–86 (`adc_fc_temp`):** Pobiera specyfikację kanału `temp_sensor` (`ADC1_CH9` na `GPIO10`) dla termistora ogniwa.

#### `src/bsp/fccu_sensors.c` (linie 88–118): Przerwanie przepływomierza flow_sensor_isr()

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 88–118)

```c
  88 | static void flow_sensor_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
  89 |     ARG_UNUSED(dev);
  90 |     ARG_UNUSED(cb);
  91 |     ARG_UNUSED(pins);
  92 | 
  93 |     unsigned int key = irq_lock();
  94 |     uint32_t now_cyc = k_cycle_get_32();
  95 |     uint32_t now_ms  = k_uptime_get_32();
  96 | 
  97 |     if (flow_has_prev) {
  98 |         uint32_t dt_ms = now_ms - flow_last_ms;
  99 |         if (dt_ms < 4000U) {
 100 |             uint32_t dt_us = k_cyc_to_us_floor32(now_cyc - flow_last_cyc);
 101 |             if (dt_us < FCCU_FLOW_DEBOUNCE_US) {
 102 |                 irq_unlock(key);
 103 |                 return;
 104 |             }
 105 |             flow_last_period_us = dt_us;
 106 |         } else {
 107 |             flow_last_period_us = 0U;
 108 |         }
 109 |     }
 110 | 
 111 |     flow_last_cyc = now_cyc;
 112 |     flow_last_ms  = now_ms;
 113 |     flow_has_prev = true;
 114 |     flow_total_pulses++;
 115 |     atomic_inc(&pulse_count);
 116 |     irq_unlock(key);
 117 | }
 118 | 
```

**Co robi ten fragment jako całość:** Uruchamia się przy KAŻDYM narastającym zboczu impulsu z przepływomierza wodoru na `GPIO6`.

- **Linie 93–95 (`irq_lock` + `k_cycle_get_32` + `k_uptime_get_32`):** Blokuje przerwania i pobiera precyzyjny licznik cykli zegara CPU (rozdzielczość ułamka mikrosekundy!) oraz czas w ms.
- **Linie 97–109 (if (`flow_has_prev`)):** Jeśli to nie pierwszy impuls: sprawdza `dt_ms` < 4000 ms (ochrona przed przekręceniem szybkiego 32-bitowego licznika cykli CPU!). Zamienia różnicę cykli na mikrosekundy (`k_cyc_to_us_floor32`). Jeśli `dt_us` < 1000 us (`FCCU_FLOW_DEBOUNCE_US`) — to szum/drganie, więc natychmiast odblokowuje przerwania i ODRZUCA impuls (`return`)! W przeciwnym razie zapisuje dokładny okres w `flow_last_period_us`.
- **Linie 111–116 (zapis nowego impulsu i `irq_unlock`):** Aktualizuje znaczniki ostatniego impulsu, zwiększa 64-bitowe `flow_total_pulses`++ oraz atomowe `pulse_count` i zwalnia blokadę przerwań.

#### `src/bsp/fccu_sensors.c` (linie 119–166): Inicjalizacja wszystkich czujników fccu_sensors_init()

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 119–166)

```c
 119 | int fccu_sensors_init(void) {
 120 |     if (gpio_is_ready_dt(&flow_sensor_pin)) {
 121 |         gpio_pin_configure_dt(&flow_sensor_pin, GPIO_INPUT);
 122 |         gpio_pin_interrupt_configure_dt(&flow_sensor_pin, GPIO_INT_EDGE_RISING);
 123 |         gpio_init_callback(&flow_cb_data, flow_sensor_isr, BIT(flow_sensor_pin.pin));
 124 |         gpio_add_callback(flow_sensor_pin.port, &flow_cb_data);
 125 |     }
 126 | 
 127 | #if FCCU_USE_EXTRA_SENSORS
 128 |     if (setup_adc_channel(&adc_lp_pressure) != 0) {
 129 |         LOG_WRN("ADC lp_pressure init failed");
 130 |     }
 131 |     if (setup_adc_channel(&adc_fc_voltage) != 0) {
 132 |         LOG_WRN("ADC fc_voltage init failed");
 133 |     }
 134 |     if (setup_adc_channel(&adc_sc_voltage) != 0) {
 135 |         LOG_WRN("ADC sc_voltage init failed");
 136 |     }
 137 |     if (setup_adc_channel(&adc_fc_current) != 0) {
 138 |         LOG_WRN("ADS1015 fc_current init failed");
 139 |     }
 140 |     if (setup_adc_channel(&adc_hp_pressure) != 0) {
 141 |         LOG_WRN("ADS1015 hp_pressure init failed");
 142 |     }
 143 | #endif
 144 | 
 145 | #if FCCU_USE_BME280
 146 |     if (bme280_dev_76 != NULL && device_is_ready(bme280_dev_76)) {
 147 |         bme280_dev = bme280_dev_76;
 148 |         LOG_INF("BME/BMP280 ready at 0x76");
 149 |     } else if (bme280_dev_77 != NULL && device_is_ready(bme280_dev_77)) {
 150 |         bme280_dev = bme280_dev_77;
 151 |         LOG_INF("BME/BMP280 ready at 0x77");
 152 |     } else {
 153 |         bme280_dev = NULL;
 154 |         LOG_WRN("BME/BMP280 not ready at 0x76 or 0x77");
 155 |     }
 156 | #endif
 157 | 
 158 | #if FCCU_USE_FC_TEMP
 159 |     if (setup_adc_channel(&adc_fc_temp) != 0) {
 160 |         LOG_WRN("ADC fc_temp (temp_sensor) init failed");
 161 |     }
 162 | #endif
 163 | 
 164 |     return 0;
 165 | }
 166 | 
```

**Co robi ten fragment jako całość:** Podpina przerwanie przepływomierza, konfiguruje kanały ADC i automatycznie wykrywa adres BME280.

- **Linie 120–125 (przepływomierz):** Konfiguruje `GPIO6` jako wejście z przerwaniem na zbocze narastające (`GPIO_INT_EDGE_RISING`) i podpina `flow_sensor_isr`.
- **Linie 127–143 (dodatkowe ADC):** Gdy `FCCU_USE_EXTRA_SENSORS` == 1, konfiguruje 5 kanałów ADC/ADS1015, logując ostrzeżenie (`LOG_WRN`) zamiast blokować start w razie braku któregoś czujnika.
- **Linie 145–156 (autodetekcja BME280 `0x76` / `0x77`):** Sprawdza najpierw adres `0x76`, potem `0x77` i zapamiętuje gotowe urządzenie w `bme280_dev`. Brak BME280 na płytce daje tylko `LOG_WRN` — sterownik normalnie pracuje dalej!
- **Linie 158–162 (ADC termistora NTC):** Konfiguruje kanał `temp_sensor` na `GPIO10`.

#### `src/bsp/fccu_sensors.c` (linie 167–245): Odczyt temperatury (read_temp), wolnych czujników (read_slow) i wszystkiego (read_all)

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 167–245)

```c
 167 | void fccu_sensors_read_temp(fccu_sensors_data_t *out) {
 168 |     if (out == NULL) {
 169 |         return;
 170 |     }
 171 | 
 172 | #if FCCU_USE_FC_TEMP
 173 |     int32_t mv = 0;
 174 |     int16_t temp_x100 = 0;
 175 |     if (read_adc_mv(&adc_fc_temp, &mv) == 0 && calc_fc_temp_x100(mv, &temp_x100)) {
 176 |         out->fc_temp_mv    = mv;
 177 |         out->fc_temp_x100  = temp_x100;
 178 |         out->fc_temp_valid = true;
 179 |     } else {
 180 |         out->fc_temp_mv    = mv;
 181 |         out->fc_temp_x100  = 0;
 182 |         out->fc_temp_valid = false;
 183 |     }
 184 | #else
 185 |     out->fc_temp_mv    = 0;
 186 |     out->fc_temp_x100  = 0;
 187 |     out->fc_temp_valid = false;
 188 | #endif
 189 | }
 190 | 
 191 | void fccu_sensors_read_slow(fccu_sensors_data_t *out) {
 192 |     if (out == NULL) {
 193 |         return;
 194 |     }
 195 | 
 196 | #if FCCU_USE_EXTRA_SENSORS
 197 |     int32_t mv = 0;
 198 |     out->lp_pressure_mv = (read_adc_mv(&adc_lp_pressure, &mv) == 0) ? mv : 0;
 199 |     out->fc_voltage_mv  = (read_adc_mv(&adc_fc_voltage, &mv) == 0)  ? mv : 0;
 200 |     out->sc_voltage_mv  = (read_adc_mv(&adc_sc_voltage, &mv) == 0)  ? mv : 0;
 201 |     out->fc_current_mv  = (read_adc_mv(&adc_fc_current, &mv) == 0)  ? mv : 0;
 202 |     out->hp_pressure_mv = (read_adc_mv(&adc_hp_pressure, &mv) == 0) ? mv : 0;
 203 | #else
 204 |     out->lp_pressure_mv = 0;
 205 |     out->fc_voltage_mv  = 0;
 206 |     out->sc_voltage_mv  = 0;
 207 |     out->fc_current_mv  = 0;
 208 |     out->hp_pressure_mv = 0;
 209 | #endif /* FCCU_USE_EXTRA_SENSORS */
 210 | 
 211 | #if FCCU_USE_BME280
 212 |     if (bme280_dev != NULL && device_is_ready(bme280_dev) && sensor_sample_fetch(bme280_dev) == 0) {
 213 |         struct sensor_value temp, press, hum;
 214 |         (void)sensor_channel_get(bme280_dev, SENSOR_CHAN_AMBIENT_TEMP, &temp);
 215 |         (void)sensor_channel_get(bme280_dev, SENSOR_CHAN_PRESS, &press);
 216 |         (void)sensor_channel_get(bme280_dev, SENSOR_CHAN_HUMIDITY, &hum);
 217 | 
 218 |         out->ambient_temp_x100     = (int16_t)(temp.val1 * 100 + temp.val2 / 10000);
 219 |         out->ambient_humidity_x100 = (uint16_t)(hum.val1 * 100 + hum.val2 / 10000);
 220 |         out->ambient_pressure_x100 = (uint16_t)(press.val1 * 100 + press.val2 / 10000);
 221 |         out->ambient_valid         = true;
 222 |     } else {
 223 |         out->ambient_temp_x100     = 0;
 224 |         out->ambient_humidity_x100 = 0;
 225 |         out->ambient_pressure_x100 = 0;
 226 |         out->ambient_valid         = false;
 227 |     }
 228 | #else
 229 |     out->ambient_temp_x100     = 0;
 230 |     out->ambient_humidity_x100 = 0;
 231 |     out->ambient_pressure_x100 = 0;
 232 |     out->ambient_valid         = false;
 233 | #endif /* FCCU_USE_BME280 */
 234 | }
 235 | 
 236 | void fccu_sensors_read_all(fccu_sensors_data_t *out) {
 237 |     if (out == NULL) {
 238 |         return;
 239 |     }
 240 | 
 241 |     memset(out, 0, sizeof(*out));
 242 |     fccu_sensors_read_temp(out);
 243 |     fccu_sensors_read_slow(out);
 244 | }
 245 | 
```

**Co robi ten fragment jako całość:** Funkcje pomiarowe wołane przez kontroler co 100 ms, co 1000 ms i przy starcie.

- **Linie 167–189 (`fccu_sensors_read_temp`):** Czyta napięcie z `GPIO10` przez `read_adc_mv()` i przelicza je wspólną funkcją `calc_fc_temp_x100(mv, &temp_x100)`. Przy sukcesie ustawia `fc_temp_valid` = `true`; przy błędzie ADC lub napięciu poza (0, 3070) mV ustawia `fc_temp_valid` = `false` i temp = 0 (co natychmiast wyzwala 100% chłodzenia wentylatora!).
- **Linie 191–234 (`fccu_sensors_read_slow`):** Gdy `FCCU_USE_EXTRA_SENSORS` == 1, czyta 5 napięć ADC/ADS1015 (błąd → 0). Następnie, gdy BME280 jest gotowy, wywołuje `sensor_sample_fetch()` i pobiera temperaturę, ciśnienie oraz wilgotność, przeliczając strukturę `sensor_value` (val1 = całości, val2 = milionowe części → `val1*100` + val2/10000) na skalę x100 i ustawiając `ambient_valid` = `true`.
- **Linie 236–244 (`fccu_sensors_read_all`):** Zeruje strukturę przez `memset` i woła po kolei `read_temp()` oraz `read_slow()`.

#### `src/bsp/fccu_sensors.c` (linie 246–285): Pobranie migawki przepływomierza (get_flow_snapshot) i reset liczników

**Kod źródłowy:** `src/bsp/fccu_sensors.c` (linie 246–285)

```c
 246 | uint32_t fccu_sensors_consume_flow_pulses(void) {
 247 |     return (uint32_t)atomic_set(&pulse_count, 0);
 248 | }
 249 | 
 250 | void fccu_sensors_get_flow_snapshot(fccu_flow_snapshot_t *out) {
 251 |     if (out == NULL) {
 252 |         return;
 253 |     }
 254 | 
 255 |     unsigned int key = irq_lock();
 256 |     uint32_t now_cyc        = k_cycle_get_32();
 257 |     uint32_t now_ms         = k_uptime_get_32();
 258 |     bool     has_prev       = flow_has_prev;
 259 |     uint32_t last_cyc       = flow_last_cyc;
 260 |     uint32_t last_ms        = flow_last_ms;
 261 |     uint32_t last_period_us = flow_last_period_us;
 262 |     uint64_t total          = flow_total_pulses;
 263 |     irq_unlock(key);
 264 | 
 265 |     uint32_t effective_period_us = 0U;
 266 |     if (has_prev && last_period_us > 0U) {
 267 |         uint32_t age_ms = now_ms - last_ms;
 268 |         if (age_ms < FCCU_FLOW_TIMEOUT_MS && age_ms < 4000U) {
 269 |             uint32_t age_us = k_cyc_to_us_floor32(now_cyc - last_cyc);
 270 |             effective_period_us = (age_us > last_period_us) ? age_us : last_period_us;
 271 |         }
 272 |     }
 273 | 
 274 |     out->effective_period_us = effective_period_us;
 275 |     out->total_pulses        = total;
 276 | }
 277 | 
 278 | void fccu_sensors_reset_flow_pulses(void) {
 279 |     unsigned int key = irq_lock();
 280 |     flow_last_period_us = 0U;
 281 |     flow_total_pulses   = 0ULL;
 282 |     flow_has_prev       = false;
 283 |     (void)atomic_set(&pulse_count, 0);
 284 |     irq_unlock(key);
 285 | }
```

**Co robi ten fragment jako całość:** Zapewnia wątkowi 100 Hz i pętli 1 Hz spójny, płynny obraz przepływu wodoru.

- **Linie 246–248 (`consume_flow_pulses`):** Atomowo odczytuje i zeruje `pulse_count` (dla trybu 1-sekundowego).
- **Linie 250–276 (`fccu_sensors_get_flow_snapshot`):** W krótkiej sekcji `irq_lock` kopiuje wszystkie zmienne przepływu do zmiennych lokalnych i natychmiast odblokowuje przerwania. Jeśli ostatni impuls był młodszy niż 1500 ms (`FCCU_FLOW_TIMEOUT_MS`), liczy ile czasu upłynęło od ostatniego impulsu (`age_us`) i wybiera WIĘKSZĄ wartość: `max(age_us, last_period_us)`! Dlaczego? Gdy przepływ nagle zwolni lub stanie, `age_us` rośnie na bieżąco, więc wskazanie płynnie opada zamiast wisieć na wysokiej liczbie, a po 1500 ms spada czysto do 0!
- **Linie 278–285 (`reset_flow_pulses`):** W sekcji `irq_lock` zeruje wszystkie liczniki przepływomierza.

---

### Plik `src/bsp/fccu_storage.h` — Menu pamięci nieulotnej Flash (NVS) (33 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_storage.h`
>
> - **Po co ten plik istnieje:** Definiuje dokładnie układ bajtów struktury zapisywanej w pamięci Flash (`fccu_persisted_cfg_t`) oraz 3 funkcje: init, load, save.
> - **Dlaczego napisano go właśnie tak:** Pola magic i version na początku struktury chronią przed wczytaniem śmieci z czystej pamięci Flash lub niezgodnych danych po aktualizacji firmware'u.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Ustawienia wentylatora i przedmuchu znikałyby po każdym wyłączeniu zasilania.

#### `src/bsp/fccu_storage.h` (linie 1–33): Struktura fccu_persisted_cfg_t i funkcje storage_init / load / save

**Kod źródłowy:** `src/bsp/fccu_storage.h` (linie 1–33)

```c
   1 | #ifndef INZYNIERKA_FCCU_STORAGE_H
   2 | #define INZYNIERKA_FCCU_STORAGE_H
   3 | 
   4 | #include <stdint.h>
   5 | #include <stdbool.h>
   6 | 
   7 | typedef struct {
   8 |     uint32_t magic;
   9 |     uint16_t version;
  10 |     uint16_t reserved;
  11 | 
  12 |     /* Ustawienia wentylatora */
  13 |     uint8_t  fan_mode;
  14 |     uint8_t  fan_manual_on;
  15 |     uint8_t  fan_manual_duty;
  16 |     uint8_t  purge_mode;
  17 |     uint16_t fan_p_gain;
  18 |     uint16_t fan_i_gain;
  19 |     uint16_t fan_d_gain;
  20 | 
  21 |     /* Ustawienia purge */
  22 |     uint16_t purge_interval_s;
  23 |     uint16_t purge_duration_ms;
  24 |     uint16_t purge_voltage_threshold_mv;
  25 |     uint8_t  purge_voltage_cooldown_s;
  26 |     uint8_t  pad[3];
  27 | } fccu_persisted_cfg_t;
  28 | 
  29 | int  fccu_storage_init(void);
  30 | bool fccu_storage_load(fccu_persisted_cfg_t *out);
  31 | int  fccu_storage_save(const fccu_persisted_cfg_t *cfg);
  32 | 
  33 | #endif //INZYNIERKA_FCCU_STORAGE_H
```

**Co robi ten fragment jako całość:** Opisuje wszystkie pola utrwalane w nieulotnej pamięci Flash.

- **Linie 7–10 (magic, version, reserved):** Nagłówek weryfikacyjny: magiczny podpis `0x46434355` ('FCCU') oraz numer wersji struktury (1).
- **Linie 12–25 (ustawienia wentylatora, purge i pad[3]):** Tryb wentylatora, stan i moc ręczna, P/I/D, tryb purge, interwał, czas otwarcia, próg napięcia, cooldown oraz 3 bajty wyrównania (pad[3]) do pełnej wielokrotności 4 bajtów.
- **Linie 28–30 (init, load, save):** Montowanie systemu plików NVS, bezpieczny odczyt (zwraca `bool`) i zapis (zwraca 0 lub kod błędu).

---

### Plik `src/bsp/fccu_storage.c` — Trwały zapis i odczyt konfiguracji w systemie plików NVS (Flash) (114 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_storage.c`
>
> - **Po co ten plik istnieje:** Montuje partycję `storage_partition` w pamięci Flash ESP32-S3 (maks. 4 sektory po 4096 B), odczytuje konfigurację ze sprawdzeniem rozmiaru, podpisu magic i wersji oraz zapisuje nowe nastawy.
> - **Dlaczego napisano go właśnie tak:** NVS (Non-Volatile Storage) sam rozkłada zapisy równomiernie po sektorach (wear-leveling) i jest odporny na nagłe odcięcie zasilania w trakcie zapisu. Jeśli klucz nie istnieje (nowa płytka), `fccu_storage_load` zwraca `false` i program używa bezpiecznych ustawień domyślnych.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Sterownik nie pamiętałby ustawień wentylatora ani purge po restarcie zasilania.

#### `src/bsp/fccu_storage.c` (linie 1–24): Nagłówki NVS, definicje partycji Flash i stałe podpisu

**Kod źródłowy:** `src/bsp/fccu_storage.c` (linie 1–24)

```c
   1 | #include "bsp/fccu_storage.h"
   2 | 
   3 | #include <string.h>
   4 | #include <zephyr/kernel.h>
   5 | #include <zephyr/device.h>
   6 | #include <zephyr/drivers/flash.h>
   7 | #include <zephyr/storage/flash_map.h>
   8 | #include <zephyr/kvss/nvs.h>
   9 | #include <zephyr/logging/log.h>
  10 | 
  11 | LOG_MODULE_REGISTER(fccu_storage, LOG_LEVEL_INF);
  12 | 
  13 | #define NVS_PARTITION        storage_partition
  14 | #define NVS_PARTITION_DEVICE PARTITION_DEVICE(NVS_PARTITION)
  15 | #define NVS_PARTITION_OFFSET PARTITION_OFFSET(NVS_PARTITION)
  16 | #define NVS_PARTITION_SIZE   PARTITION_SIZE(NVS_PARTITION)
  17 | 
  18 | #define FCCU_STORAGE_CFG_ID  1U
  19 | #define FCCU_STORAGE_MAGIC   0x46434355U /* "FCCU" */
  20 | #define FCCU_STORAGE_VERSION 1U
  21 | 
  22 | static struct nvs_fs nvs_handle;
  23 | static bool storage_ready = false;
  24 | 
```

**Co robi ten fragment jako całość:** Wiąże moduł z partycją `storage_partition` z mapy pamięci ESP32-S3.

- **Linie 1–10 (#include + LOG_MODULE_REGISTER):** Sterowniki Flash, Flash Map i NVS Zephyra oraz rejestracja logów '`fccu_storage`'.
- **Linie 12–15 (`NVS_PARTITION*`):** Makra pobierające urządzenie, adres początkowy i rozmiar partycji '`storage_partition`'.
- **Linie 17–19 (CFG_ID = `1U`, MAGIC = `0x46434355U`, VERSION = `1U`):** Stały klucz w NVS (1), 4-bajtowy podpis ASCII 'FCCU' (`0x46`='F', `0x43`='C', `0x43`='C', `0x55`='U') oraz numer wersji formatu (1).
- **Linie 21–22 (`nvs_handle`, `storage_ready`):** Prywatny uchwyt systemu plików NVS i flaga informująca, czy montowanie się powiodło.

#### `src/bsp/fccu_storage.c` (linie 25–63): Montowanie systemu plików NVS: fccu_storage_init()

**Kod źródłowy:** `src/bsp/fccu_storage.c` (linie 25–63)

```c
  25 | int fccu_storage_init(void) {
  26 |     struct flash_pages_info info;
  27 | 
  28 |     nvs_handle.flash_device = NVS_PARTITION_DEVICE;
  29 |     if (!device_is_ready(nvs_handle.flash_device)) {
  30 |         LOG_ERR("Flash device not ready");
  31 |         return -ENODEV;
  32 |     }
  33 | 
  34 |     nvs_handle.offset = NVS_PARTITION_OFFSET;
  35 |     int rc = flash_get_page_info_by_offs(nvs_handle.flash_device, nvs_handle.offset, &info);
  36 |     if (rc != 0) {
  37 |         LOG_ERR("Unable to get flash page info: %d", rc);
  38 |         return rc;
  39 |     }
  40 | 
  41 |     uint32_t sectors = (uint32_t)(NVS_PARTITION_SIZE / info.size);
  42 |     if (sectors < 2U) {
  43 |         LOG_ERR("storage_partition too small for NVS");
  44 |         return -ENOSPC;
  45 |     }
  46 |     if (sectors > 4U) {
  47 |         sectors = 4U;
  48 |     }
  49 | 
  50 |     nvs_handle.sector_size  = (uint16_t)info.size;
  51 |     nvs_handle.sector_count = (uint16_t)sectors;
  52 | 
  53 |     rc = nvs_mount(&nvs_handle);
  54 |     if (rc != 0) {
  55 |         LOG_ERR("NVS mount failed: %d", rc);
  56 |         return rc;
  57 |     }
  58 | 
  59 |     storage_ready = true;
  60 |     LOG_INF("NVS mounted (%u sectors x %u B)", nvs_handle.sector_count, nvs_handle.sector_size);
  61 |     return 0;
  62 | }
  63 | 
```

**Co robi ten fragment jako całość:** Sprawdza kość Flash, rozmiar strony kasowania i montuje system NVS.

- **Linie 28–32 (sprawdzenie gotowości Flash):** Jeśli pamięć Flash nie jest gotowa → `LOG_ERR` i zwrot `-ENODEV`.
- **Linie 34–39 (`flash_get_page_info_by_offs`):** Pyta sterownik Flash o rozmiar sektora kasowania (na ESP32-S3 to 4096 B).
- **Linie 41–50 (wyliczenie liczby sektorów: 2..4):** NVS wymaga co najmniej 2 sektorów (by móc bezpiecznie przenosić dane przy czyszczeniu); powyżej 4 ograniczamy do 4, żeby start (skanowanie NVS) był błyskawiczny.
- **Linie 52–60 (`nvs_mount` + `storage_ready` = `true`):** Montuje NVS, ustawia flagę gotowości i loguje 'NVS mounted (4 sectors x 4096 B)'.

#### `src/bsp/fccu_storage.c` (linie 64–114): Odczyt (fccu_storage_load) i zapis (fccu_storage_save)

**Kod źródłowy:** `src/bsp/fccu_storage.c` (linie 64–114)

```c
  64 | bool fccu_storage_load(fccu_persisted_cfg_t *out) {
  65 |     if (!storage_ready || out == NULL) {
  66 |         return false;
  67 |     }
  68 | 
  69 |     fccu_persisted_cfg_t tmp;
  70 |     ssize_t rc = nvs_read(&nvs_handle, FCCU_STORAGE_CFG_ID, &tmp, sizeof(tmp));
  71 |     if (rc != (ssize_t)sizeof(tmp)) {
  72 |         LOG_INF("No saved FCCU config in Flash (using defaults)");
  73 |         return false;
  74 |     }
  75 | 
  76 |     if (tmp.magic != FCCU_STORAGE_MAGIC || tmp.version != FCCU_STORAGE_VERSION) {
  77 |         LOG_WRN("Saved FCCU config mismatch (magic/version), using defaults");
  78 |         return false;
  79 |     }
  80 | 
  81 |     *out = tmp;
  82 |     return true;
  83 | }
  84 | 
  85 | int fccu_storage_save(const fccu_persisted_cfg_t *cfg) {
  86 |     if (!storage_ready || cfg == NULL) {
  87 |         return -ENODEV;
  88 |     }
  89 | 
  90 |     fccu_persisted_cfg_t record;
  91 |     memset(&record, 0, sizeof(record));
  92 | 
  93 |     record.magic                      = FCCU_STORAGE_MAGIC;
  94 |     record.version                    = FCCU_STORAGE_VERSION;
  95 |     record.fan_mode                   = cfg->fan_mode;
  96 |     record.fan_manual_on              = cfg->fan_manual_on;
  97 |     record.fan_manual_duty            = cfg->fan_manual_duty;
  98 |     record.fan_p_gain                 = cfg->fan_p_gain;
  99 |     record.fan_i_gain                 = cfg->fan_i_gain;
 100 |     record.fan_d_gain                 = cfg->fan_d_gain;
 101 |     record.purge_mode                 = cfg->purge_mode;
 102 |     record.purge_interval_s           = cfg->purge_interval_s;
 103 |     record.purge_duration_ms          = cfg->purge_duration_ms;
 104 |     record.purge_voltage_threshold_mv = cfg->purge_voltage_threshold_mv;
 105 |     record.purge_voltage_cooldown_s   = cfg->purge_voltage_cooldown_s;
 106 | 
 107 |     ssize_t rc = nvs_write(&nvs_handle, FCCU_STORAGE_CFG_ID, &record, sizeof(record));
 108 |     if (rc < 0) {
 109 |         LOG_ERR("NVS write failed: %d", (int)rc);
 110 |         return (int)rc;
 111 |     }
 112 | 
 113 |     return 0;
 114 | }
```

**Co robi ten fragment jako całość:** Bezpieczna weryfikacja danych przy odczycie oraz czysty zapis całej struktury.

- **Linie 64–83 (`fccu_storage_load`):** Sprawdza `storage_ready` i out != `NULL`. Czyta rekord spod klucza 1 przez `nvs_read()`. Jeśli rozmiar nie zgadza się z `sizeof(tmp)` (np. pusta pamięć) lub magic/version nie pasują — loguje informację i zwraca `false` (użyj domyślnych). Tylko w pełni zweryfikowany rekord kopiuje do `*out` i zwraca `true`.
- **Linie 85–113 (`fccu_storage_save`):** Zeruje lokalny bufor record przez `memset` (żeby bajty pad[3] były zawsze 0 — NVS wtedy nie robi zbędnych zapisów do Flasha, gdy nic się nie zmieniło!), wpisuje MAGIC, VERSION i 11 pól konfiguracji, woła `nvs_write()` i zwraca 0 albo ujemny kod błędu.

---

### Plik `src/bsp/fccu_watchdog.h` — Menu sprzętowego watchdoga (strażnika zawieszenia) (7 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_watchdog.h`
>
> - **Po co ten plik istnieje:** Deklaruje dwie funkcje: uruchomienie watchdoga (`fccu_watchdog_init`) i jego resetowanie w pętli głównej (`fccu_watchdog_feed`).
> - **Dlaczego napisano go właśnie tak:** Minimalny interfejs ukrywający detale konfiguracji kanału WDT Zephyra.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Program nie miałby sprzętowej ochrony przed zawieszeniem.

#### `src/bsp/fccu_watchdog.h` (linie 1–7): Deklaracje init i feed

**Kod źródłowy:** `src/bsp/fccu_watchdog.h` (linie 1–7)

```c
   1 | #ifndef INZYNIERKA_FCCU_WATCHDOG_H
   2 | #define INZYNIERKA_FCCU_WATCHDOG_H
   3 | 
   4 | int  fccu_watchdog_init(void);
   5 | void fccu_watchdog_feed(void);
   6 | 
   7 | #endif //INZYNIERKA_FCCU_WATCHDOG_H
```

**Co robi ten fragment jako całość:** Dwie proste funkcje strażnika systemu.

- **Linie 1–7 (`#ifndef`, init, feed, `#endif`):** Uruchomienie 2-sekundowego stopera i funkcja 'nakarmienia psa' w każdym obrocie pętli.

---

### Plik `src/bsp/fccu_watchdog.c` — Konfiguracja i obsługa sprzętowego watchdoga ESP32-S3 (2000 ms) (46 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/fccu_watchdog.c`
>
> - **Po co ten plik istnieje:** Uruchamia wbudowany w krzem ESP32-S3 układ `&wdt0` z limitem 2000 ms: brak karmienia przez 2 s natychmiast twardo resetuje cały mikrokontroler.
> - **Dlaczego napisano go właśnie tak:** Flaga `WDT_OPT_PAUSE_HALTED_BY_DBG` zatrzymuje stoper watchdoga, gdy zatrzymasz procesor na pułapce w debuggerze (OpenOCD), więc watchdog nie będzie Ci przeszkadzał podczas debugowania!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Zawieszenie się programu mogłoby zostawić otwarte zawory bez żadnego restartu.

#### `src/bsp/fccu_watchdog.c` (linie 1–46): Inicjalizacja kanału WDT (2000 ms) i funkcja fccu_watchdog_feed()

**Kod źródłowy:** `src/bsp/fccu_watchdog.c` (linie 1–46)

```c
   1 | #include "bsp/fccu_watchdog.h"
   2 | #include "fccu_config.h"
   3 | 
   4 | #include <zephyr/kernel.h>
   5 | #include <zephyr/drivers/watchdog.h>
   6 | #include <zephyr/logging/log.h>
   7 | 
   8 | LOG_MODULE_REGISTER(fccu_wdt, LOG_LEVEL_INF);
   9 | 
  10 | static const struct device *const wdt = DEVICE_DT_GET(DT_ALIAS(watchdog0));
  11 | static int wdt_channel_id = -1;
  12 | 
  13 | int fccu_watchdog_init(void) {
  14 |     if (!device_is_ready(wdt)) {
  15 |         LOG_ERR("Watchdog device not ready");
  16 |         return -ENODEV;
  17 |     }
  18 | 
  19 |     struct wdt_timeout_cfg wdt_config = {
  20 |             .flags = WDT_FLAG_RESET_SOC,
  21 |             .window.min = 0U,
  22 |             .window.max = FCCU_WDT_TIMEOUT_MS,
  23 |             .callback = NULL
  24 |     };
  25 | 
  26 |     wdt_channel_id = wdt_install_timeout(wdt, &wdt_config);
  27 |     if (wdt_channel_id < 0) {
  28 |         LOG_ERR("Watchdog install timeout failed: %d", wdt_channel_id);
  29 |         return wdt_channel_id;
  30 |     }
  31 | 
  32 |     int err = wdt_setup(wdt, WDT_OPT_PAUSE_HALTED_BY_DBG);
  33 |     if (err < 0) {
  34 |         LOG_ERR("Watchdog setup failed: %d", err);
  35 |         return err;
  36 |     }
  37 | 
  38 |     LOG_INF("Watchdog initialized (%u ms)", FCCU_WDT_TIMEOUT_MS);
  39 |     return 0;
  40 | }
  41 | 
  42 | void fccu_watchdog_feed(void) {
  43 |     if (wdt_channel_id >= 0) {
  44 |         (void)wdt_feed(wdt, wdt_channel_id);
  45 |     }
  46 | }
```

**Co robi ten fragment jako całość:** Kompletna implementacja strażnika zawieszenia.

- **Linie 8–11 (LOG, wdt z `DT_ALIAS(watchdog0)`, `wdt_channel_id` = -1):** Pobiera sprzętowy watchdog z aliasu w `.dts` i zapamiętuje ID kanału (-1 oznacza jeszcze nieuruchomiony).
- **Linie 13–24 (`fccu_watchdog_init` — konfiguracja okna):** Sprawdza gotowość wdt, po czym ustawia strukturę `wdt_timeout_cfg`: akcja `WDT_FLAG_RESET_SOC` (twardy reset całego układu), okno od 0 do 2000 ms (`FCCU_WDT_TIMEOUT_MS`), bez callbacku programowego.
- **Linie 26–39 (`wdt_install_timeout` + `wdt_setup`):** Instaluje kanał timeoutu, uruchamia watchdog z opcją pauzy podczas debugowania (`WDT_OPT_PAUSE_HALTED_BY_DBG`) i loguje 'Watchdog initialized (2000 ms)'.
- **Linie 42–46 (`fccu_watchdog_feed`):** Jeśli kanał został zainstalowany (>= 0), resetuje licznik sprzętowy przez `wdt_feed()`.

---

### Plik `src/bsp/system_status.h` — Menu sygnalizacji stanu diodą LED (19 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/system_status.h`
>
> - **Po co ten plik istnieje:** Definiuje 3 stany wizualne diody statusu CAN (`STATUS_CAN_OK`, `STATUS_CAN_ERROR`, STATUS_TEST) oraz 3 funkcje: init, set, get.
> - **Dlaczego napisano go właśnie tak:** Dzięki osobnej funkcji `get_system_status()` możemy w testach `test_fccu_can.c` sprawdzać, czy `fccu_can.c` poprawnie przełącza diodę między OK a ERROR.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Moduł CAN i `main.c` nie mogłyby sterować diodą diagnostyczną.

#### `src/bsp/system_status.h` (linie 1–19): Wyliczenie can_status i funkcje dostępu

**Kod źródłowy:** `src/bsp/system_status.h` (linie 1–19)

```c
   1 | //
   2 | // Created by pawel on 12/05/2026.
   3 | //
   4 | 
   5 | #ifndef SYSTEM_STATUS_H
   6 | #define SYSTEM_STATUS_H
   7 | 
   8 | typedef enum {
   9 |     STATUS_CAN_OK,
  10 |     STATUS_CAN_ERROR,
  11 |     STATUS_TEST
  12 | } can_status;
  13 | 
  14 | // Funkcje dostępu (API modułu)
  15 | void init_system_status(void);
  16 | void set_system_status(can_status new_status);
  17 | can_status get_system_status(void);
  18 | 
  19 | #endif //SYSTEM_STATUS_H
```

**Co robi ten fragment jako całość:** Prosty interfejs diagnostycznej diody LED.

- **Linie 8–12 (`typedef` `enum` `can_status`):** `STATUS_CAN_OK` (1 krótkie mignięcie co 1 s), `STATUS_CAN_ERROR` (2 szybkie mignięcia co 1 s — brak potwierdzenia CAN/`BUS_OFF`), STATUS_TEST (świeci ciągle).
- **Linie 15–17 (init, set, get):** Uruchomienie diody, zmiana wzorca mrugania oraz odczyt bieżącego statusu.

---

### Plik `src/bsp/system_status.c` — Dedykowany wątek mrugania diodą statusu CAN z natychmiastowym wybudzaniem (86 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/bsp/system_status.c`
>
> - **Po co ten plik istnieje:** Steruje diodą na `GPIO12` (`can_led0`) w osobnym wątku o najniższym priorytecie (7), wyświetlając czytelny wzorzec mignięć dla stanu sieci CAN.
> - **Dlaczego napisano go właśnie tak:** Zmienna `current_status` ma kwalifikator `volatile` (bo zmienia ją inny wątek — `fccu_can.c`!), a `set_system_status()` woła `k_wakeup(led_thread_id)`, dzięki czemu zmiana błędu na OK natychmiast przerywa sen `k_msleep()` zamiast czekać do końca cyklu.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Użytkownik na bolidzie nie widziałby na płytce gołym okiem, czy magistrala CAN działa poprawnie.

#### `src/bsp/system_status.c` (linie 1–15): Pin diody z Devicetree i zmienna volatile current_status

**Kod źródłowy:** `src/bsp/system_status.c` (linie 1–15)

```c
   1 | //
   2 | // Created by pawel on 12/05/2026.
   3 | //
   4 | 
   5 | #include <zephyr/kernel.h>
   6 | #include <zephyr/drivers/gpio.h>
   7 | #include "system_status.h"
   8 | 
   9 | // Pobranie pinu can_led0 z Devicetree
  10 | static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_NODELABEL(can_led0), gpios);
  11 | 
  12 | // Wewnętrzna zmienna przechowująca stan - musi używać nowego typu
  13 | static volatile can_status current_status = STATUS_CAN_ERROR;
  14 | 
  15 | // DEDYKOWANY WĄTEK DIODY (Thread)
```

**Co robi ten fragment jako całość:** Konfiguruje dostęp do `GPIO12` i współdzielony stan między wątkami.

- **Linia 10 (`GPIO_DT_SPEC_GET`(`DT_NODELABEL(can_led0)`, gpios)):** Pobiera pin diody statusu CAN (`GPIO12`) z pliku `.dts`.
- **Linia 13 (`static` `volatile` `can_status` `current_status` = `STATUS_CAN_ERROR`):** Domyślnie startuje w stanie błędu (dopóki CAN nie potwierdzi transmisji). Słowo `volatile` zmusza kompilator, by wątek LED zawsze czytał świeżą wartość z RAM!

#### `src/bsp/system_status.c` (linie 16–62): Wątek mrugania diodą (led_thread_function) i K_THREAD_DEFINE

**Kod źródłowy:** `src/bsp/system_status.c` (linie 16–62)

```c
  16 | void led_thread_function(void) {
  17 |     if (!device_is_ready(led.port)) {
  18 |         return;
  19 |     }
  20 |     gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
  21 |     while (1) {
  22 |         // Kopiujemy status, żeby nie zmienił się w ułamku sekundy podczas mrugania
  23 |         can_status active_status = current_status;
  24 |         switch (active_status) {
  25 |             case STATUS_CAN_OK:
  26 |                 gpio_pin_set_dt(&led, 1);
  27 |                 k_msleep(100);
  28 |                 if (current_status != active_status) continue;
  29 | 
  30 |                 gpio_pin_set_dt(&led, 0);
  31 |                 k_msleep(900);
  32 |                 break;
  33 | 
  34 |             case STATUS_CAN_ERROR:
  35 |                 gpio_pin_set_dt(&led, 1);
  36 |                 k_msleep(100);
  37 |                 if (current_status != active_status) continue;
  38 | 
  39 |                 gpio_pin_set_dt(&led, 0);
  40 |                 k_msleep(100);
  41 |                 if (current_status != active_status) continue;
  42 | 
  43 |                 gpio_pin_set_dt(&led, 1);
  44 |                 k_msleep(100);
  45 |                 if (current_status != active_status) continue;
  46 | 
  47 |                 gpio_pin_set_dt(&led, 0);
  48 |                 k_msleep(700);
  49 |                 break;
  50 | 
  51 |             case STATUS_TEST:
  52 |                 gpio_pin_set_dt(&led, 1);
  53 |                 // Czekamy w nieskończoność (K_FOREVER), aż ktoś nas wybudzi z zewnątrz
  54 |                 k_sleep(K_FOREVER);
  55 |                 break;
  56 |         }
  57 |     }
  58 | }
  59 | 
  60 | // Rejestracja wątku
  61 | K_THREAD_DEFINE(led_thread_id, 512, led_thread_function, NULL, NULL, NULL, 7, 0, 0);
  62 | 
```

**Co robi ten fragment jako całość:** Nieskończona pętla generująca wzorce błysków zależnie od stanu CAN.

- **Linie 16–22 (gotowość, konfiguracja i kopia `active_status`):** Konfiguruje pin jako wyjście, a na początku każdego obrotu pętli kopiuje `current_status` do lokalnego `active_status`.
- **Linie 24–31 (`STATUS_CAN_OK` — 1 błysk / sekundę):** Świeci 100 ms, gaśnie 900 ms. Po każdym `k_msleep` sprawdza, czy status się w międzyczasie nie zmienił (wtedy natychmiast zaczyna nowy wzorzec przez `continue`).
- **Linie 33–49 (`STATUS_CAN_ERROR` — 2 szybkie błyski / sekundę):** 100 ms ON, 100 ms OFF, 100 ms ON, 700 ms OFF — od razu rozpoznawalny wzorzec awarii CAN / braku ACK!
- **Linie 51–55 (STATUS_TEST — światło ciągłe):** Zapala diodę na stałe i usypia wątek na zawsze (`K_FOREVER`), aż wybudzi go `k_wakeup()`.
- **Linia 61 (`K_THREAD_DEFINE(led_thread_id, 512, ..., 7, 0, 0)`):** Stos 512 B, priorytet 7 (najniższy w całym projekcie — dioda nigdy nie opóźni sterowania ogniwem ani CAN!).

#### `src/bsp/system_status.c` (linie 63–86): Funkcje API: init_system_status(), set_system_status(), get_system_status()

**Kod źródłowy:** `src/bsp/system_status.c` (linie 63–86)

```c
  63 | // INICJALIZACJA I API
  64 | void init_system_status(void) {
  65 |     if (!device_is_ready(led.port)) {
  66 |         return;
  67 |     }
  68 | 
  69 |     gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
  70 | 
  71 |     // Status ustawiamy na błąd, a wątek uruchomiony wyżej automatycznie zacznie mrugać!
  72 |     set_system_status(STATUS_CAN_ERROR);
  73 | }
  74 | 
  75 | void set_system_status(can_status new_status) {
  76 |     if (current_status == new_status) return;
  77 | 
  78 |     current_status = new_status;
  79 | 
  80 |     //Natychmiastowe przerwanie k_msleep() w wątku led_thread!
  81 |     k_wakeup(led_thread_id);
  82 | }
  83 | 
  84 | can_status get_system_status(void) {
  85 |     return current_status;
  86 | }
```

**Co robi ten fragment jako całość:** Bezpieczny dostęp do diody z pozostałych modułów.

- **Linie 64–73 (`init_system_status`):** Konfiguruje pin jako wyjście i ustawia początkowy status `STATUS_CAN_ERROR`.
- **Linie 75–82 (`set_system_status`):** Jeśli status się nie zmienił — od razu wychodzi (nie budzi niepotrzebnie wątku). Gdy się zmienił — wpisuje nową wartość i natychmiast wybudza wątek LED przez `k_wakeup(led_thread_id)`.
- **Linie 84–86 (`get_system_status`):** Zwraca aktualny status.

---

## Część VII. Tłumacz sieci pojazdu — warstwa komunikacji src/comm/ (2 pliki — linijka po linijce)

To jedyna warstwa projektu, która korzysta ze wspólnej biblioteki zespołu `lib-can-definitions` (`candef.h`). Odpowiada za tłumaczenie naszych struktur w C na surowe bajty ramek 29-bitowego CAN oraz odwrotnie — rozpakowywanie przychodzących rozkazów na zdarzenia w kolejce `fccu_event_q`.

---

### Plik `src/comm/fccu_can.h` — Menu warstwy CAN i struktura paczki telemetrycznej fccu_telemetry_t (37 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/comm/fccu_can.h`
>
> - **Po co ten plik istnieje:** Definiuje strukturę `fccu_telemetry_t` (zbierającą wszystkie pomiary wysyłane co sekundę), 5 funkcji komunikacyjnych oraz warunkowe haki testowe (`#ifdef CONFIG_ZTEST`).
> - **Dlaczego napisano go właśnie tak:** Haki `fccu_can_set_device_for_test()` i `fccu_can_reset_for_test()` istnieją WYŁĄCZNIE podczas budowania testów jednostkowych (`CONFIG_ZTEST`) — w produkcyjnym firmware na ESP32-S3 nie zajmują ani jednego bajta!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Kontroler, `main.c` i testy CAN nie mogłyby się skompilować.

#### `src/comm/fccu_can.h` (linie 1–37): Struktura telemetrii, 5 funkcji CAN i haki testowe CONFIG_ZTEST

**Kod źródłowy:** `src/comm/fccu_can.h` (linie 1–37)

```c
   1 | #ifndef INZYNIERKA_FCCU_CAN_H
   2 | #define INZYNIERKA_FCCU_CAN_H
   3 | 
   4 | #include <stdbool.h>
   5 | #include <stdint.h>
   6 | #include "fccu_state.h"
   7 | 
   8 | typedef struct {
   9 |     fccu_state_t state;
  10 |     uint8_t      main_valve;
  11 |     uint8_t      purge_valve;
  12 |     uint8_t      fan_state;
  13 |     uint8_t      fan_duty;
  14 |     uint32_t     total_volume_x1000;
  15 |     uint16_t     lp_pressure_x100;
  16 |     uint16_t     hp_pressure_x100;
  17 |     int16_t      fc_voltage_x100;
  18 |     int16_t      fc_current_x100;
  19 |     int16_t      fc_temp_x100;
  20 |     int16_t      ambient_temp_x100;
  21 |     uint16_t     ambient_humidity_x100;
  22 |     uint16_t     ambient_pressure_x100;
  23 | } fccu_telemetry_t;
  24 | 
  25 | int  fccu_can_init(void);
  26 | void fccu_can_send_telemetry(const fccu_telemetry_t *tel);
  27 | void fccu_can_send_state(uint8_t state, uint8_t main_valve, uint8_t purge_valve, uint8_t fan_state, uint8_t fan_duty);
  28 | void fccu_can_send_flow_fast(uint32_t flow_x1000);
  29 | bool fccu_can_get_mcu_fc_voltage_mv(int32_t *out_mv, uint32_t now_ms);
  30 | 
  31 | #ifdef CONFIG_ZTEST
  32 | struct device;
  33 | void fccu_can_set_device_for_test(const struct device *dev);
  34 | void fccu_can_reset_for_test(void);
  35 | #endif
  36 | 
  37 | #endif //INZYNIERKA_FCCU_CAN_H
```

**Co robi ten fragment jako całość:** Kompletny interfejs sieciowy sterownika FCCU.

- **Linie 7–22 (`fccu_telemetry_t`):** Wszystkie wielkości przekazywane do `fccu_can_send_telemetry()`: stan, zawory, wentylator, `total_volume_x1000` (skala 0,001 Ln dla `0x506`!), ciśnienia LP/HP x100, napięcie/prąd stosu x100, temperatura ogniwa x100 oraz 3 pomiary otoczenia BME280 x100.
- **Linie 24–28 (5 funkcji produkcyjnych):** `fccu_can_init`, `fccu_can_send_telemetry` (1 Hz), `fccu_can_send_state` (`0x500`, 100 Hz i zdarzenia), `fccu_can_send_flow_fast` (`0x507`, 100 Hz), `fccu_can_get_mcu_fc_voltage_mv` (napięcie z ramki `0x104` MCU).
- **Linie 30–34 (`#ifdef CONFIG_ZTEST`):** Dwie funkcje widoczne tylko w testach ztest do podpięcia atrapy kontrolera CAN i resetu stanu wewnętrznego przed każdym testem.

---

### Plik `src/comm/fccu_can.c` — Pełna obsługa magistrali CAN: filtry 29-bit, odbiór RX, wysyłka TX, BUS_OFF i napięcie MCU 0x104 (388 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `src/comm/fccu_can.c`
>
> - **Po co ten plik istnieje:** Konfiguruje sprzętowy kontroler TWAI, zakłada 7 filtrów odbiorczych 29-bit (`0x510`–`0x513`, `0x520`–`0x521`, `0x104`), rozpakowuje komendy (z kompatybilnością wsteczną 1B/4B!), mnoży surowe napięcie z MCU `0x104` razy 2 (skala 0,002 V), nadaje wszystkie ramki telemetryczne (w tym `0x506` w skali 0,001 Ln) i podnosi magistralę po błędzie `BUS_OFF`.
> - **Dlaczego napisano go właśnie tak:** Ramka `0x500` jest wysyłana wyłącznie z `fccu_can_send_state()` (z `K_NO_WAIT`), a NIE duplikowana w `send_telemetry()`. Wszystkie zmienne napięcia MCU współdzielone z przerwaniem RX są chronione sekcją `irq_lock()`.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** FCCU całkowicie straciłoby łączność z resztą pojazdu (MCU, SWU, TCU) oraz z testerem PC.

#### `src/comm/fccu_can.c` (linie 1–58): Nagłówki, urządzenie CAN, zmienne wewnętrzne, haki testowe i callback potwierdzenia TX

**Kod źródłowy:** `src/comm/fccu_can.c` (linie 1–58)

```c
   1 | #include "comm/fccu_can.h"
   2 | #include "candef.h"
   3 | #include "fccu_config.h"
   4 | #include "fccu_events.h"
   5 | #include "bsp/system_status.h"
   6 | 
   7 | #include <errno.h>
   8 | #include <zephyr/kernel.h>
   9 | #include <zephyr/sys/atomic.h>
  10 | #include <zephyr/drivers/can.h>
  11 | #include <zephyr/logging/log.h>
  12 | #include <zephyr/irq.h>
  13 | 
  14 | LOG_MODULE_REGISTER(fccu_can, LOG_LEVEL_INF);
  15 | 
  16 | #ifdef CONFIG_ZTEST
  17 | static const struct device *can_dev = NULL;
  18 | #else
  19 | static const struct device *const can_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_canbus));
  20 | #endif
  21 | 
  22 | static atomic_t can_tx_acked         = ATOMIC_INIT(0);
  23 | static int32_t  mcu_fc_voltage_mv    = 0;
  24 | static uint32_t mcu_fc_voltage_ts_ms = 0U;
  25 | static bool     mcu_fc_voltage_seen  = false;
  26 | 
  27 | static bool fccu_can_is_ready(void) {
  28 | #ifdef CONFIG_ZTEST
  29 |     return (can_dev != NULL) && device_is_ready(can_dev);
  30 | #else
  31 |     return device_is_ready(can_dev);
  32 | #endif
  33 | }
  34 | 
  35 | #ifdef CONFIG_ZTEST
  36 | void fccu_can_set_device_for_test(const struct device *dev) {
  37 |     can_dev = dev;
  38 | }
  39 | 
  40 | void fccu_can_reset_for_test(void) {
  41 |     unsigned int key = irq_lock();
  42 |     (void)atomic_set(&can_tx_acked, 0);
  43 |     mcu_fc_voltage_mv    = 0;
  44 |     mcu_fc_voltage_ts_ms = 0U;
  45 |     mcu_fc_voltage_seen  = false;
  46 |     irq_unlock(key);
  47 | }
  48 | #endif
  49 | 
  50 | static void can_tx_cb(const struct device *dev, int error, void *user_data) {
  51 |     ARG_UNUSED(dev);
  52 |     ARG_UNUSED(user_data);
  53 | 
  54 |     if (error == 0) {
  55 |         atomic_set(&can_tx_acked, 1);
  56 |     }
  57 | }
  58 | 
```

**Co robi ten fragment jako całość:** Przygotowuje uchwyt kontrolera CAN, atomową flagę ACK oraz bezpieczne zmienne na napięcie z MCU.

- **Linie 1–13 (#include + LOG_MODULE_REGISTER):** Podłącza `candef.h` (wygenerowany z pliku DBC!), konfigurację, zdarzenia, `system_status.h` oraz sterownik CAN Zephyra.
- **Linie 15–19 (`#ifdef CONFIG_ZTEST vs` produkcja):** W testach `can_dev` jest zmiennym wskaźnikiem (ustawianym na atrapę); na płytce ESP32-S3 to stały wskaźnik DEVICE_DT_GET(`DT_CHOSEN(zephyr_canbus)`) wskazujący `&twai`.
- **Linie 21–24 (`can_tx_acked` + zmienne napięcia MCU):** Atomowy znacznik potwierdzenia dostarczenia ramki (ACK) oraz 3 zmienne przechowujące ostatnie napięcie ogniwa z MCU `0x104`, czas jego odbioru i flagę czy ramka kiedykolwiek przyszła.
- **Linie 27–48 (`fccu_can_is_ready` + haki `CONFIG_ZTEST`):** `fccu_can_is_ready()` w testach sprawdza też `can_dev` != `NULL` (na płytce samo `device_is_ready`, co eliminuje ostrzeżenie `-Werror=address`!). `fccu_can_reset_for_test()` czyści stan przed każdym testem.
- **Linie 50–57 (`can_tx_cb`):** Callback wywoływany przez sterownik CAN po wysłaniu ramki: jeśli error == 0 (inny węzeł na magistrali potwierdził ramkę bitem ACK), ustawia `can_tx_acked` = 1.

#### `src/comm/fccu_can.c` (linie 59–169): Odbiornik ramek CAN w tle: can_rx_callback()

**Kod źródłowy:** `src/comm/fccu_can.c` (linie 59–169)

```c
  59 | static void can_rx_callback(const struct device *dev, struct can_frame *frame, void *user_data) {
  60 |     ARG_UNUSED(dev);
  61 |     ARG_UNUSED(user_data);
  62 | 
  63 |     fccu_event_t evt = {
  64 |             .timestamp_ms = k_uptime_get_32()
  65 |     };
  66 | 
  67 |     switch (frame->id) {
  68 |         case CANDEF_FCCU_SYSTEM_ENABLE_FRAME_ID: {
  69 |             struct candef_fccu_system_enable_t msg;
  70 |             if (candef_fccu_system_enable_unpack(&msg, frame->data, frame->dlc) == 0) {
  71 |                 evt.type = FCCU_EVT_CAN_SYSTEM_ENABLE;
  72 |                 evt.data.u8_val = msg.cmd_system_enable;
  73 |                 (void)fccu_event_post(&evt);
  74 |             }
  75 |             break;
  76 |         }
  77 | 
  78 |         case CANDEF_FCCU_MAIN_VALVE_COMMAND_FRAME_ID: {
  79 |             struct candef_fccu_main_valve_command_t msg;
  80 |             if (candef_fccu_main_valve_command_unpack(&msg, frame->data, frame->dlc) == 0) {
  81 |                 evt.type = FCCU_EVT_CAN_MAIN_VALVE;
  82 |                 evt.data.u8_val = msg.cmd_main_valve;
  83 |                 (void)fccu_event_post(&evt);
  84 |             }
  85 |             break;
  86 |         }
  87 | 
  88 |         case CANDEF_FCCU_MANUAL_PURGE_FRAME_ID: {
  89 |             struct candef_fccu_manual_purge_t msg;
  90 |             if (candef_fccu_manual_purge_unpack(&msg, frame->data, frame->dlc) == 0 &&
  91 |                 msg.cmd_manual_purge == CANDEF_FCCU_MANUAL_PURGE_CMD_MANUAL_PURGE_TRIGGER_PURGE_CHOICE) {
  92 |                 evt.type = FCCU_EVT_CAN_MANUAL_PURGE;
  93 |                 (void)fccu_event_post(&evt);
  94 |             }
  95 |             break;
  96 |         }
  97 | 
  98 |         case CANDEF_FCCU_FAN_FRAME_ID: {
  99 |             struct candef_fccu_fan_t msg;
 100 |             if (candef_fccu_fan_unpack(&msg, frame->data, frame->dlc) == 0) {
 101 |                 evt.type = FCCU_EVT_CAN_FAN_CMD;
 102 |                 evt.data.fan_cmd.on = msg.cmd_fan_on;
 103 |                 evt.data.fan_cmd.duty = msg.cmd_fan_duty;
 104 |                 (void)fccu_event_post(&evt);
 105 |             } else if (frame->dlc == 1U) {
 106 |                 /* Kompatybilność wsteczna ze starą 1-bajtową ramką 0x513 */
 107 |                 evt.type = FCCU_EVT_CAN_FAN_CMD;
 108 |                 evt.data.fan_cmd.on = (uint8_t)(frame->data[0] & 0x01U);
 109 |                 evt.data.fan_cmd.duty = (evt.data.fan_cmd.on != 0U) ? FCCU_FAN_DUTY_MAX_PCT : FCCU_FAN_DUTY_MIN_PCT;
 110 |                 (void)fccu_event_post(&evt);
 111 |             }
 112 |             break;
 113 |         }
 114 | 
 115 |         case CANDEF_FCCU_FAN_SETTINGS_FRAME_ID: {
 116 |             struct candef_fccu_fan_settings_t msg;
 117 |             if (candef_fccu_fan_settings_unpack(&msg, frame->data, frame->dlc) == 0) {
 118 |                 evt.type = FCCU_EVT_CAN_FAN_SETTINGS;
 119 |                 evt.data.fan_settings.mode   = msg.fan_mode;
 120 |                 evt.data.fan_settings.p_gain = msg.p_gain;
 121 |                 evt.data.fan_settings.i_gain = msg.i_gain;
 122 |                 evt.data.fan_settings.d_gain = msg.d_gain;
 123 |                 (void)fccu_event_post(&evt);
 124 |             }
 125 |             break;
 126 |         }
 127 | 
 128 |         case CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID: {
 129 |             struct candef_fccu_valve_settings_t msg;
 130 |             if (candef_fccu_valve_settings_unpack(&msg, frame->data, frame->dlc) == 0) {
 131 |                 evt.type = FCCU_EVT_CAN_VALVE_SETTINGS;
 132 |                 evt.data.valve_settings.interval_s           = (msg.purge_interval_s > 0) ? (uint16_t)msg.purge_interval_s : 0U;
 133 |                 evt.data.valve_settings.duration_ms          = msg.purge_duration_ms;
 134 |                 evt.data.valve_settings.has_voltage_cfg      = 1U;
 135 |                 evt.data.valve_settings.mode                 = msg.purge_mode;
 136 |                 evt.data.valve_settings.voltage_threshold_mv = msg.purge_voltage_threshold_mv;
 137 |                 evt.data.valve_settings.voltage_cooldown_s   = msg.purge_voltage_cooldown_s;
 138 |                 (void)fccu_event_post(&evt);
 139 |             } else if (frame->dlc == 4U) {
 140 |                 /* Kompatybilność wsteczna ze starą 4-bajtową ramką 0x521 */
 141 |                 int16_t  interval_raw = (int16_t)((uint16_t)frame->data[0] | ((uint16_t)frame->data[1] << 8));
 142 |                 uint16_t duration_raw = (uint16_t)((uint16_t)frame->data[2] | ((uint16_t)frame->data[3] << 8));
 143 | 
 144 |                 evt.type = FCCU_EVT_CAN_VALVE_SETTINGS;
 145 |                 evt.data.valve_settings.interval_s      = (interval_raw > 0) ? (uint16_t)interval_raw : 0U;
 146 |                 evt.data.valve_settings.duration_ms     = duration_raw;
 147 |                 evt.data.valve_settings.has_voltage_cfg = 0U;
 148 |                 (void)fccu_event_post(&evt);
 149 |             }
 150 |             break;
 151 |         }
 152 | 
 153 |         case CANDEF_MCU_ANALOG_FUEL_CELL_FRAME_ID: {
 154 |             struct candef_mcu_analog_fuel_cell_t msg;
 155 |             if (candef_mcu_analog_fuel_cell_unpack(&msg, frame->data, frame->dlc) == 0) {
 156 |                 unsigned int key = irq_lock();
 157 |                 mcu_fc_voltage_mv    = (int32_t)msg.fuel_cell_output_voltage * 2;
 158 |                 mcu_fc_voltage_ts_ms = evt.timestamp_ms;
 159 |                 mcu_fc_voltage_seen  = true;
 160 |                 irq_unlock(key);
 161 |             }
 162 |             break;
 163 |         }
 164 | 
 165 |         default:
 166 |             break;
 167 |     }
 168 | }
 169 | 
```

**Co robi ten fragment jako całość:** Uruchamia się przy odebraniu każdej z 7 dopuszczonych przez filtry ramek; rozpakowuje sygnały przez `candef_*_unpack`() i wrzuca zdarzenia do kolejki.

- **Linie 63–65 (`fccu_event_t` evt = { .`timestamp_ms` = `k_uptime_get_32()` }):** Od razu stempluje czas odebrania ramki (jeszcze w przerwaniu RX!).
- **Linie 68–95 (`0x510` ENABLE, `0x511` `MAIN_VALVE`, `0x512` MANUAL_PURGE):** Rozpakowuje komendy przez funkcje `candef_*_unpack`(). Dla `0x512` wrzuca zdarzenie TYLKO gdy sygnał równa się `TRIGGER_PURGE` (wartość 0 jest ignorowana!).
- **Linie 97–111 (`0x513` `FCCU_FAN` + kompatybilność wsteczna 1 B):** Rozpakowuje nową 2-bajtową ramkę (on + duty). Jeśli ktoś wysłał starą 1-bajtową ramkę (dlc == 1), ręcznie odczytuje bit 0 i zamienia 1 → 100%, 0 → 0%!
- **Linie 113–124 (`0x520` `FCCU_FAN_SETTINGS`):** Rozpakowuje tryb wentylatora oraz wzmocnienia P, I, D i wysyła zdarzenie `FCCU_EVT_CAN_FAN_SETTINGS`.
- **Linie 126–151 (`0x521` `FCCU_VALVE_SETTINGS` + kompatybilność wsteczna 4 B):** Rozpakowuje pełną 8-bajtową ramkę (ustawiając `has_voltage_cfg` = `1U`; ujemny interwał np. -1 zamienia na `0U`). Jeśli przyszła stara 4-bajtowa ramka (dlc == 4), ręcznie skleja dwa bajty little-endian interwału i czasu otwarcia oraz ustawia `has_voltage_cfg` = `0U`, żeby NIE nadpisać zapisanych ustawień napięciowych!
- **Linie 153–164 (`0x104` `MCU_ANALOG_FUEL_CELL` — KRYTYCZNE MNOŻENIE x2!):** Rozpakowuje napięcie ogniwa z MCU. W pliku DBC sygnał ma skalę 0,002 V (= 2 mV na jednostkę), więc linia 157 mnoży surową wartość przez 2: (`int32_t`)msg.`fuel_cell_output_voltage` × 2! Zapis do 3 zmiennych odbywa się atomowo w sekcji `irq_lock()`.

#### `src/comm/fccu_can.c` (linie 170–227): Inicjalizacja filtrów (fccu_can_init) i odczyt napięcia MCU (fccu_can_get_mcu_fc_voltage_mv)

**Kod źródłowy:** `src/comm/fccu_can.c` (linie 170–227)

```c
 170 | int fccu_can_init(void) {
 171 |     if (!fccu_can_is_ready()) {
 172 |         LOG_ERR("CAN device not ready");
 173 |         return -ENODEV;
 174 |     }
 175 | 
 176 |     static const uint32_t rx_ids[] = {
 177 |             CANDEF_FCCU_SYSTEM_ENABLE_FRAME_ID,
 178 |             CANDEF_FCCU_MAIN_VALVE_COMMAND_FRAME_ID,
 179 |             CANDEF_FCCU_MANUAL_PURGE_FRAME_ID,
 180 |             CANDEF_FCCU_FAN_FRAME_ID,
 181 |             CANDEF_FCCU_FAN_SETTINGS_FRAME_ID,
 182 |             CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID,
 183 |             CANDEF_MCU_ANALOG_FUEL_CELL_FRAME_ID
 184 |     };
 185 | 
 186 |     for (size_t i = 0; i < ARRAY_SIZE(rx_ids); i++) {
 187 |         const struct can_filter filter = {
 188 |                 .flags = CAN_FILTER_IDE,
 189 |                 .id    = rx_ids[i],
 190 |                 .mask  = CAN_EXT_ID_MASK
 191 |         };
 192 | 
 193 |         int ret = can_add_rx_filter(can_dev, can_rx_callback, NULL, &filter);
 194 |         if (ret < 0) {
 195 |             LOG_ERR("Failed to add CAN RX filter 0x%03x: %d", rx_ids[i], ret);
 196 |             return ret;
 197 |         }
 198 |     }
 199 | 
 200 |     int ret = can_start(can_dev);
 201 |     if (ret != 0) {
 202 |         LOG_ERR("Failed to start CAN: %d", ret);
 203 |         return ret;
 204 |     }
 205 | 
 206 |     return 0;
 207 | }
 208 | 
 209 | bool fccu_can_get_mcu_fc_voltage_mv(int32_t *out_mv, uint32_t now_ms) {
 210 |     if (out_mv == NULL) {
 211 |         return false;
 212 |     }
 213 | 
 214 |     unsigned int key = irq_lock();
 215 |     bool     seen = mcu_fc_voltage_seen;
 216 |     uint32_t ts   = mcu_fc_voltage_ts_ms;
 217 |     int32_t  mv   = mcu_fc_voltage_mv;
 218 |     irq_unlock(key);
 219 | 
 220 |     if (!seen || (now_ms - ts) > FCCU_MCU_VOLTAGE_TIMEOUT_MS) {
 221 |         return false;
 222 |     }
 223 | 
 224 |     *out_mv = mv;
 225 |     return true;
 226 | }
 227 | 
```

**Co robi ten fragment jako całość:** Rejestruje 7 dokładnych filtrów sprzętowych 29-bit, startuje CAN oraz udostępnia bezpieczny odczyt napięcia z kontrolą ważności 2000 ms.

- **Linie 170–207 (`fccu_can_init`):** Sprawdza gotowość urządzenia (`-ENODEV` przy błędzie), w pętli zakłada 7 filtrów z flagą `CAN_FILTER_IDE` (29-bit Extended ID) i pełną maską `CAN_EXT_ID_MASK` (przepuszcza wyłącznie dokładne ID — odciąża procesor od obcych ramek w pojeździe!), po czym uruchamia kontroler przez `can_start()`.
- **Linie 209–226 (`fccu_can_get_mcu_fc_voltage_mv`):** Chroni przed `NULL`, kopiuje w `irq_lock()` flagę seen, czas ts i wartość mv. Jeśli nigdy nie przyszła ramka `0x104` lub (`now_ms` - ts) > 2000 ms → zwraca `false` (stary pomiar odrzucony!). W przeciwnym razie wpisuje `*out_mv` = mv i zwraca `true`.

#### `src/comm/fccu_can.c` (linie 228–388): Nadawanie ramek CAN: send_state (0x500), send_telemetry (0x502/506/503/504) i send_flow_fast (0x507)

**Kod źródłowy:** `src/comm/fccu_can.c` (linie 228–388)

```c
 228 | void fccu_can_send_state(uint8_t state, uint8_t main_valve, uint8_t purge_valve, uint8_t fan_state, uint8_t fan_duty) {
 229 |     if (!fccu_can_is_ready()) {
 230 |         return;
 231 |     }
 232 | 
 233 |     struct candef_fccu_state_t state_msg = {
 234 |             .state       = state,
 235 |             .main_valve  = main_valve,
 236 |             .purge_valve = purge_valve,
 237 |             .fan_state   = fan_state,
 238 |             .fan_duty    = fan_duty
 239 |     };
 240 | 
 241 |     struct can_frame state_frame = {
 242 |             .id    = CANDEF_FCCU_STATE_FRAME_ID,
 243 |             .dlc   = CANDEF_FCCU_STATE_LENGTH,
 244 |             .flags = CAN_FRAME_IDE
 245 |     };
 246 | 
 247 |     if (candef_fccu_state_pack(state_frame.data, &state_msg, sizeof(state_frame.data)) > 0) {
 248 |         (void)can_send(can_dev, &state_frame, K_NO_WAIT, can_tx_cb, NULL);
 249 |     }
 250 | }
 251 | 
 252 | void fccu_can_send_telemetry(const fccu_telemetry_t *tel) {
 253 |     if (tel == NULL) {
 254 |         return;
 255 |     }
 256 | 
 257 |     if (!fccu_can_is_ready()) {
 258 |         set_system_status(STATUS_CAN_ERROR);
 259 |         return;
 260 |     }
 261 | 
 262 |     enum can_state state;
 263 |     struct can_bus_err_cnt err_cnt;
 264 |     if (can_get_state(can_dev, &state, &err_cnt) == 0) {
 265 |         if (state == CAN_STATE_BUS_OFF) {
 266 |             LOG_WRN("CAN BUS_OFF detected, attempting recovery...");
 267 |             set_system_status(STATUS_CAN_ERROR);
 268 | #ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
 269 |             (void)can_recover(can_dev, K_MSEC(100));
 270 | #endif
 271 |             return;
 272 |         }
 273 |         if (state == CAN_STATE_STOPPED) {
 274 |             set_system_status(STATUS_CAN_ERROR);
 275 |             return;
 276 |         }
 277 |     }
 278 | 
 279 |     int prev_acked = (int)atomic_set(&can_tx_acked, 0);
 280 |     int tx_err = -EIO;
 281 | 
 282 |     /* 1. Ramka FCCU_HYDROGEN (0x502, 6 bajtów: LP, HP, Leakage) */
 283 |     struct candef_fccu_hydrogen_t h2_msg = {
 284 |             .h2_lp_pressure  = tel->lp_pressure_x100,
 285 |             .h2_hp_pressure  = tel->hp_pressure_x100,
 286 |             .leakage_voltage = 0
 287 |     };
 288 | 
 289 |     struct can_frame h2_frame = {
 290 |             .id    = CANDEF_FCCU_HYDROGEN_FRAME_ID,
 291 |             .dlc   = CANDEF_FCCU_HYDROGEN_LENGTH,
 292 |             .flags = CAN_FRAME_IDE
 293 |     };
 294 | 
 295 |     if (candef_fccu_hydrogen_pack(h2_frame.data, &h2_msg, sizeof(h2_frame.data)) > 0) {
 296 |         tx_err = can_send(can_dev, &h2_frame, K_MSEC(10), can_tx_cb, NULL);
 297 |     }
 298 | 
 299 |     /* 2. Ramka FCCU_HYDROGEN_TOTAL (0x506, 4 bajty — skala DBC 0.001 Ln: 1000 = 1.000 Ln) */
 300 |     struct candef_fccu_hydrogen_total_t h2_total_msg = {
 301 |             .h2_total_volume = tel->total_volume_x1000
 302 |     };
 303 | 
 304 |     struct can_frame h2_total_frame = {
 305 |             .id    = CANDEF_FCCU_HYDROGEN_TOTAL_FRAME_ID,
 306 |             .dlc   = CANDEF_FCCU_HYDROGEN_TOTAL_LENGTH,
 307 |             .flags = CAN_FRAME_IDE
 308 |     };
 309 | 
 310 |     if (candef_fccu_hydrogen_total_pack(h2_total_frame.data, &h2_total_msg, sizeof(h2_total_frame.data)) > 0) {
 311 |         int ret = can_send(can_dev, &h2_total_frame, K_MSEC(10), can_tx_cb, NULL);
 312 |         if (ret != 0) {
 313 |             tx_err = ret;
 314 |         }
 315 |     }
 316 | 
 317 | #if FCCU_USE_EXTRA_SENSORS
 318 |     /* 3. Ramka FCCU_POWER (0x503, 8 bajtów) */
 319 |     struct candef_fccu_power_t pwr_msg = {
 320 |             .fc_voltage   = tel->fc_voltage_x100,
 321 |             .fc_current   = tel->fc_current_x100,
 322 |             .dcdc_voltage = 0,
 323 |             .dcdc_current = 0
 324 |     };
 325 | 
 326 |     struct can_frame pwr_frame = {
 327 |             .id    = CANDEF_FCCU_POWER_FRAME_ID,
 328 |             .dlc   = CANDEF_FCCU_POWER_LENGTH,
 329 |             .flags = CAN_FRAME_IDE
 330 |     };
 331 | 
 332 |     if (candef_fccu_power_pack(pwr_frame.data, &pwr_msg, sizeof(pwr_frame.data)) > 0) {
 333 |         int ret = can_send(can_dev, &pwr_frame, K_MSEC(10), can_tx_cb, NULL);
 334 |         if (ret != 0) {
 335 |             tx_err = ret;
 336 |         }
 337 |     }
 338 | #endif
 339 | 
 340 | #if FCCU_USE_BME280 || FCCU_USE_FC_TEMP
 341 |     /* 4. Ramka FCCU_ENVIRONMENT (0x504, 8 bajtów) */
 342 |     struct candef_fccu_environment_t env_msg = {
 343 |             .fc_temp_c        = tel->fc_temp_x100,
 344 |             .ambient_temp_c   = tel->ambient_temp_x100,
 345 |             .ambient_humidity = tel->ambient_humidity_x100,
 346 |             .ambient_pressure = tel->ambient_pressure_x100
 347 |     };
 348 | 
 349 |     struct can_frame env_frame = {
 350 |             .id    = CANDEF_FCCU_ENVIRONMENT_FRAME_ID,
 351 |             .dlc   = CANDEF_FCCU_ENVIRONMENT_LENGTH,
 352 |             .flags = CAN_FRAME_IDE
 353 |     };
 354 | 
 355 |     if (candef_fccu_environment_pack(env_frame.data, &env_msg, sizeof(env_frame.data)) > 0) {
 356 |         int ret = can_send(can_dev, &env_frame, K_MSEC(10), can_tx_cb, NULL);
 357 |         if (ret != 0) {
 358 |             tx_err = ret;
 359 |         }
 360 |     }
 361 | #endif
 362 | 
 363 |     if (tx_err == 0 && prev_acked == 1) {
 364 |         set_system_status(STATUS_CAN_OK);
 365 |     } else {
 366 |         set_system_status(STATUS_CAN_ERROR);
 367 |     }
 368 | }
 369 | 
 370 | void fccu_can_send_flow_fast(uint32_t flow_x1000) {
 371 |     if (!fccu_can_is_ready()) {
 372 |         return;
 373 |     }
 374 | 
 375 |     struct candef_fccu_hydrogen_flow_t msg = {
 376 |             .h2_flow = flow_x1000
 377 |     };
 378 | 
 379 |     struct can_frame frame = {
 380 |             .id    = CANDEF_FCCU_HYDROGEN_FLOW_FRAME_ID,
 381 |             .dlc   = CANDEF_FCCU_HYDROGEN_FLOW_LENGTH,
 382 |             .flags = CAN_FRAME_IDE
 383 |     };
 384 | 
 385 |     if (candef_fccu_hydrogen_flow_pack(frame.data, &msg, sizeof(frame.data)) > 0) {
 386 |         (void)can_send(can_dev, &frame, K_NO_WAIT, NULL, NULL);
 387 |     }
 388 | }
```

**Co robi ten fragment jako całość:** Pakuje dane funkcjami `candef_*_pack`(), obsługuje awarię `BUS_OFF` i steruje diodą statusu CAN.

- **Linie 228–250 (`fccu_can_send_state` — `0x500`):** Pakuje 2-bajtową ramkę stanu i wysyła ją z `K_NO_WAIT` (nigdy nie blokuje głównej pętli 10 ms!) oraz flagą `CAN_FRAME_IDE`.
- **Linie 252–280 (`fccu_can_send_telemetry` — kontrola stanu magistrali i `BUS_OFF`):** Sprawdza `NULL` i gotowość urządzenia. Pyta `can_get_state()`: jeśli magistrala wpadła w stan `CAN_STATE_BUS_OFF` (np. zwarcie przewodów CAN), loguje ostrzeżenie, przełącza diodę na `STATUS_CAN_ERROR` i próbuje podnieść kontroler przez `can_recover`(`can_dev`, `K_MSEC(100)`)! Przy `CAN_STATE_STOPPED` również raportuje błąd i wychodzi.
- **Linie 281–318 (ramki `0x502` HYDROGEN i `0x506` HYDROGEN_TOTAL):** Odczytuje i zeruje `can_tx_acked` (sprawdzając, czy poprzednie ramki zostały potwierdzone przez sieć). Wysyła `0x502` (LP/HP ciśnienia, 6 B) oraz `0x506` (4 B — UWAGA: przekazuje bezpośrednio `tel->total_volume_x1000` w skali 0,001 Ln, więc 1000 daje bajty E8 03 00 00 = 1,000 Ln!). Brak duplikatu ramki `0x500`!
- **Linie 320–360 (warunkowe ramki `0x503` POWER i `0x504` ENVIRONMENT):** `0x503` (napięcie i prąd FC, 8 B) wysyła się przy `FCCU_USE_EXTRA_SENSORS` == 1; `0x504` (temperatura ogniwa + BME280, 8 B) wysyła się przy `FCCU_USE_BME280` || `FCCU_USE_FC_TEMP`.
- **Linie 362–367 (aktualizacja diody statusu LED):** Jeśli żadna wysyłka nie zwróciła błędu (`tx_err` == 0) ORAZ poprzedni cykl dostał sprzętowe potwierdzenie ACK (`prev_acked` == 1) → `STATUS_CAN_OK` (1 mignięcie/s); w przeciwnym razie `STATUS_CAN_ERROR` (2 szybkie mignięcia/s).
- **Linie 370–388 (`fccu_can_send_flow_fast` — `0x507`):** Wywoływana z wątku 100 Hz: pakuje 32-bitową wartość `flow_x1000` (skala 0,001 Ln/min) w 4 bajty i nadaje z `K_NO_WAIT`.

---

## Część VIII. Zestaw 62 testów automatycznych — folder tests/ (10 plików — linijka po linijce)

Zamiast testować zmiany wyłącznie „na żywym ogniwie”, zbudowaliśmy profesjonalny zestaw 62 automatycznych testów w frameworku Zephyr ztest, podzielony na 8 tematycznych zestawów (suites). Wszystkie 62 testy uruchamiają się w 0,07 sekundy w symulatorze QEMU (bez podłączania płytki!) albo bezpośrednio na ESP32-S3, weryfikując każdy warunek brzegowy, przepełnienie licznika, błąd Flasha, błąd NTC, zanik CAN oraz pakowanie każdego bajtu ramek CAN.

> [!TIP]
> **Jak czytać testy ztest (dla początkujących)?**
>
> - `ZTEST_SUITE(nazwa, ..., before_each, ...)` — definiuje grupę testów. Funkcja `before_each` uruchamia się automatycznie PRZED KAŻDYM pojedynczym testem, żeby wyzerować stan i zagwarantować, że testy na siebie nie wpływają.
> - `ZTEST(nazwa_grupy, nazwa_testu)` { ... } — pojedynczy scenariusz testowy.
> - **`zassert_equal(A, B)` / `zassert_true(X)` / `zassert_false(X)` / `zassert_within(A, cel, tolerancja)` / `zassert_not_null(P)` — „sędzia” (asercja):** jeśli warunek jest fałszywy, test natychmiast zgłasza FAIL z dokładnym numerem linii!

---

### Plik `tests/CMakeLists.txt` — Przepis na zbudowanie wszystkich 62 testów ztest (34 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/CMakeLists.txt`
>
> - **Po co ten plik istnieje:** Kompiluje prawdziwe pliki produkcyjne z ../`src/core`/ i ../`src/comm`/ razem z 8 plikami testowymi z `tests/src`/ pod tymi samymi surowymi flagami `-Wall -Wextra -Werror`.
> - **Dlaczego napisano go właśnie tak:** Dodanie `BOARD_ROOT` na katalog nadrzędny pozwala odpalać testy zarówno na symulatorze (-b `qemu_cortex_m3` -t run), jak i na prawdziwej płytce (-b `fccu_v2`/esp32s3/procpu).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Nie dałoby się uruchomić ani jednego testu jednostkowego.

#### `tests/CMakeLists.txt` (linie 1–34): Konfiguracja CMake, ścieżki nagłówków, źródła i flagi -Werror

**Kod źródłowy:** `tests/CMakeLists.txt` (linie 1–34)

```cmake
   1 | cmake_minimum_required(VERSION 3.20.0)
   2 | 
   3 | list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
   4 | 
   5 | find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
   6 | project(fccu_unit_tests)
   7 | 
   8 | target_include_directories(app PRIVATE
   9 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src
  10 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core
  11 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/bsp
  12 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/comm
  13 |         ${CMAKE_CURRENT_SOURCE_DIR}/../../lib-can-definitions
  14 | )
  15 | 
  16 | target_sources(app PRIVATE
  17 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_controller.c
  18 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_state.c
  19 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_valves.c
  20 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_fan.c
  21 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/core/fccu_flow.c
  22 |         ${CMAKE_CURRENT_SOURCE_DIR}/../src/comm/fccu_can.c
  23 |         src/test_fccu_state.c
  24 |         src/test_fccu_valves.c
  25 |         src/test_fccu_fan.c
  26 |         src/test_fccu_flow.c
  27 |         src/test_fccu_scaling.c
  28 |         src/test_fccu_events.c
  29 |         src/test_fccu_control_loop.c
  30 |         src/test_fccu_can.c
  31 | )
  32 | 
  33 | # Rygorystyczna kontrola jakości kodu testów i testowanych modułów
  34 | target_compile_options(app PRIVATE -Wall -Wextra -Werror)
```

**Co robi ten fragment jako całość:** Łączy 6 prawdziwych plików źródłowych firmware'u z 8 plikami testowymi.

- **Linie 1–6 (`cmake_minimum_required`, `BOARD_ROOT`, `find_package`, project):** Ładuje Zephyra i rejestruje projekt '`fccu_unit_tests`'.
- **Linie 8–14 (`target_include_directories`):** Wskazuje wszystkie foldery nagłówków projektu oraz `../../lib-can-definitions` (dla `candef.h`).
- **Linie 16–31 (`target_sources`):** Kompiluje 6 plików produkcyjnych (`fccu_controller`, state, valves, fan, flow, can) oraz 8 plików `test_*.c` (plik `fccu_scaling.h` testowany jest bezpośrednio jako nagłówek).
- **Linia 34 (`target_compile_options` ... `-Wall -Wextra -Werror`):** Wymusza taką samą nienaganną jakość kodu w testach jak w firmware.

---

### Plik `tests/prj.conf` — Konfiguracja Kconfig projektu testowego (4 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/prj.conf`
>
> - **Po co ten plik istnieje:** Włącza framework ztest, logowanie oraz API CAN wraz z trybem ręcznego recovery (potrzebne dla testów `fccu_can.c`).
> - **Dlaczego napisano go właśnie tak:** Minimalny zestaw opcji pozwalający uruchomić testy na dowolnej architekturze (QEMU ARM Cortex-M3, `native_sim`, ESP32-S3).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Testy nie skompilowałyby się z powodu braku nagłówków ztest lub funkcji CAN.

#### `tests/prj.conf` (linie 1–4): Cztery przełączniki Kconfig dla testów

**Kod źródłowy:** `tests/prj.conf` (linie 1–4)

```ini
   1 | CONFIG_ZTEST=y
   2 | CONFIG_LOG=y
   3 | CONFIG_CAN=y
   4 | CONFIG_CAN_MANUAL_RECOVERY_MODE=y
```

**Co robi ten fragment jako całość:** Aktywuje ztest, logi i interfejs CAN.

- **Linia 1 (`CONFIG_ZTEST=y`):** Włącza framework testów jednostkowych Zephyra.
- **Linia 2 (`CONFIG_LOG=y`):** Włącza makra `LOG_INF`/WRN/ERR w testowanych plikach `fccu_controller.c` i `fccu_can.c`.
- **Linie 3–4 (`CONFIG_CAN=y`, `CONFIG_CAN_MANUAL_RECOVERY_MODE=y`):** Włącza API sterownika CAN i funkcję `can_recover()` weryfikowaną przez test `BUS_OFF`.

---

### Plik `tests/src/test_fccu_state.c` — 7 testów maszyny stanów i timeoutu CAN 3000 ms (135 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_state.c`
>
> - **Po co ten plik istnieje:** Weryfikuje każde przejście maszyny stanów, zachowanie przy auto-starcie, ignorowanie błędnych komend, blokadę powrotu z STOPPED, failsafe 3000 ms, przepełnienie `uint32_t` i odporność na `NULL`.
> - **Dlaczego napisano go właśnie tak:** Testuje każdy wariant brzegowy — w tym dokładnie 2999 ms (brak STOP) vs 3000 ms (STOP) oraz przejście licznika przez `UINT32_MAX`.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Utracilibyśmy automatyczną kontrolę poprawności maszyny stanów.

#### `tests/src/test_fccu_state.c` (linie 1–28): Konfiguracja zestawu i test 1: stan startowy + auto-start

**Kod źródłowy:** `tests/src/test_fccu_state.c` (linie 1–28)

```c
   1 | #include <zephyr/ztest.h>
   2 | #include "fccu_state.h"
   3 | #include "fccu_config.h"
   4 | 
   5 | static fccu_state_ctx_t ctx;
   6 | 
   7 | static void before_each(void *f) {
   8 |     ARG_UNUSED(f);
   9 |     fccu_state_init(&ctx);
  10 | }
  11 | 
  12 | ZTEST_SUITE(fccu_state_tests, NULL, NULL, before_each, NULL, NULL);
  13 | 
  14 | ZTEST(fccu_state_tests, test_init_and_auto_start_behavior) {
  15 | zassert_equal(ctx.state, STATE_INIT);
  16 | zassert_equal(ctx.last_can_rx_ms, 0U);
  17 | 
  18 | fccu_state_t next = fccu_state_step(&ctx, 500U);
  19 | #if FCCU_AUTO_START_FROM_INIT
  20 | zassert_equal(next, STATE_RUNNING);
  21 |     zassert_equal(ctx.state, STATE_RUNNING);
  22 |     zassert_equal(ctx.last_can_rx_ms, 500U);
  23 | #else
  24 | zassert_equal(next, STATE_INIT);
  25 | zassert_equal(ctx.state, STATE_INIT);
  26 | #endif
  27 | }
  28 | 
```

**Co robi ten fragment jako całość:** Resetuje ctx przed każdym testem i sprawdza zachowanie zaraz po włączeniu.

- **Linie 1–12 (`before_each` + `ZTEST_SUITE`):** Przed każdym testem wywołuje `fccu_state_init(&ctx)`, gwarantując czysty `STATE_INIT`.
- **Linie 14–27 (`test_init_and_auto_start_behavior`):** Sprawdza stan INIT i czas 0, a po `fccu_state_step(500U)` weryfikuje przejście do RUNNING (przy `FCCU_AUTO_START_FROM_INIT`==1) lub pozostanie w INIT (przy ==0).

#### `tests/src/test_fccu_state.c` (linie 29–80): Testy 2 i 3: pełny cykl przejść, restart z STOPPED i błędne komendy

**Kod źródłowy:** `tests/src/test_fccu_state.c` (linie 29–80)

```c
  29 | ZTEST(fccu_state_tests, test_transitions_and_restart) {
  30 | zassert_equal(ctx.state, STATE_INIT);
  31 | 
  32 | fccu_state_set_enable(&ctx, 1U, 1000U);
  33 | zassert_equal(ctx.state, STATE_STARTING);
  34 | zassert_equal(ctx.last_can_rx_ms, 1000U);
  35 | 
  36 | zassert_equal(fccu_state_step(&ctx, 1500U), STATE_RUNNING);
  37 | zassert_equal(ctx.last_can_rx_ms, 1500U);
  38 | 
  39 | fccu_state_set_enable(&ctx, 0U, 2000U);
  40 | zassert_equal(ctx.state, STATE_STOPPED);
  41 | zassert_equal(ctx.last_can_rx_ms, 2000U);
  42 | 
  43 | /* W stanie STOPPED krok maszyny nie może samoczynnie uruchomić systemu */
  44 | zassert_equal(fccu_state_step(&ctx, 2200U), STATE_STOPPED);
  45 | 
  46 | /* Ponowne uruchomienie ze stanu STOPPED */
  47 | fccu_state_set_enable(&ctx, 1U, 2500U);
  48 | zassert_equal(ctx.state, STATE_STARTING);
  49 | zassert_equal(fccu_state_step(&ctx, 2600U), STATE_RUNNING);
  50 | zassert_equal(ctx.last_can_rx_ms, 2600U);
  51 | }
  52 | 
  53 | ZTEST(fccu_state_tests, test_enable_edge_cases_and_invalid_cmd) {
  54 | /* Niepoprawna komenda (> 1) w INIT nie zmienia stanu, ale odświeża czas RX */
  55 | fccu_state_set_enable(&ctx, 2U, 1000U);
  56 | zassert_equal(ctx.state, STATE_INIT);
  57 | zassert_equal(ctx.last_can_rx_ms, 1000U);
  58 | 
  59 | /* Przejście do RUNNING */
  60 | fccu_state_set_enable(&ctx, 1U, 1200U);
  61 | zassert_equal(fccu_state_step(&ctx, 1500U), STATE_RUNNING);
  62 | 
  63 | /* Ponowne enable=1 w RUNNING utrzymuje RUNNING i odświeża watchdog CAN */
  64 | fccu_state_set_enable(&ctx, 1U, 2000U);
  65 | zassert_equal(ctx.state, STATE_RUNNING);
  66 | zassert_equal(ctx.last_can_rx_ms, 2000U);
  67 | 
  68 | /* Niepoprawna komenda w RUNNING nie zatrzymuje układu */
  69 | fccu_state_set_enable(&ctx, 99U, 2500U);
  70 | zassert_equal(ctx.state, STATE_RUNNING);
  71 | zassert_equal(ctx.last_can_rx_ms, 2500U);
  72 | 
  73 | /* Ponowne enable=0 w STOPPED utrzymuje STOPPED */
  74 | fccu_state_set_enable(&ctx, 0U, 3000U);
  75 | zassert_equal(ctx.state, STATE_STOPPED);
  76 | fccu_state_set_enable(&ctx, 0U, 3100U);
  77 | zassert_equal(ctx.state, STATE_STOPPED);
  78 | zassert_equal(ctx.last_can_rx_ms, 3100U);
  79 | }
  80 | 
```

**Co robi ten fragment jako całość:** Sprawdza normalną pracę, ręczne zatrzymanie, brak samoczynnego startu ze STOPPED oraz odporność na śmieciowe komendy (2, 99).

- **Linie 29–51 (`test_transitions_and_restart`):** Przechodzi pełną ścieżkę INIT → STARTING → RUNNING → STOPPED, upewnia się, że `fccu_state_step()` w STOPPED NIE uruchamia systemu sam, po czym ponownie uruchamia komendą enable=1.
- **Linie 53–79 (`test_enable_edge_cases_and_invalid_cmd`):** Weryfikuje, że błędna komenda (2 lub 99) nie zmienia stanu (ale odświeża czas RX), ponowne enable=1 w RUNNING odświeża timer CAN, a ponowne enable=0 w STOPPED utrzymuje STOPPED.

#### `tests/src/test_fccu_state.c` (linie 81–135): Testy 4–7: failsafe 3000 ms, ignorowanie poza RUNNING, wraparound uint32_t i NULL

**Kod źródłowy:** `tests/src/test_fccu_state.c` (linie 81–135)

```c
  81 | ZTEST(fccu_state_tests, test_failsafe_can_timeout) {
  82 | fccu_state_set_enable(&ctx, 1U, 1000U);
  83 | fccu_state_step(&ctx, 1000U);
  84 | 
  85 | /* Tuż przed timeoutem -> nadal RUNNING */
  86 | zassert_false(fccu_state_check_failsafe(&ctx, 1000U + FCCU_CAN_TIMEOUT_MS - 1U));
  87 | zassert_equal(ctx.state, STATE_RUNNING);
  88 | 
  89 | /* Odświeżenie komunikacji resetuje timer */
  90 | fccu_state_notify_can_rx(&ctx, 3500U);
  91 | zassert_false(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS - 1U));
  92 | 
  93 | /* Osiągnięcie timeoutu -> awaryjny STOP */
  94 | zassert_true(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS));
  95 | zassert_equal(ctx.state, STATE_STOPPED);
  96 | 
  97 | /* Kolejne wywołanie już w STOPPED zwraca false */
  98 | zassert_false(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS + 1000U));
  99 | }
 100 | 
 101 | ZTEST(fccu_state_tests, test_failsafe_ignored_outside_running) {
 102 | /* STATE_INIT */
 103 | zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
 104 | zassert_equal(ctx.state, STATE_INIT);
 105 | 
 106 | /* STATE_STARTING */
 107 | fccu_state_set_enable(&ctx, 1U, 1000U);
 108 | zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
 109 | zassert_equal(ctx.state, STATE_STARTING);
 110 | 
 111 | /* STATE_STOPPED */
 112 | fccu_state_set_enable(&ctx, 0U, 1000U);
 113 | zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
 114 | zassert_equal(ctx.state, STATE_STOPPED);
 115 | }
 116 | 
 117 | ZTEST(fccu_state_tests, test_failsafe_uint32_wraparound) {
 118 | fccu_state_set_enable(&ctx, 1U, UINT32_MAX - 1000U);
 119 | fccu_state_step(&ctx, UINT32_MAX - 1000U);
 120 | 
 121 | /* Po przepełnieniu licznika minęło 2000 ms i 2999 ms -> brak timeoutu */
 122 | zassert_false(fccu_state_check_failsafe(&ctx, 999U));
 123 | zassert_false(fccu_state_check_failsafe(&ctx, 1998U));
 124 | /* Minęło dokładnie FCCU_CAN_TIMEOUT_MS (3000 ms) -> STOP */
 125 | zassert_true(fccu_state_check_failsafe(&ctx, 1999U));
 126 | zassert_equal(ctx.state, STATE_STOPPED);
 127 | }
 128 | 
 129 | ZTEST(fccu_state_tests, test_null_pointer_safety) {
 130 | fccu_state_init(NULL);
 131 | fccu_state_notify_can_rx(NULL, 100U);
 132 | fccu_state_set_enable(NULL, 1U, 100U);
 133 | zassert_equal(fccu_state_step(NULL, 100U), STATE_STOPPED);
 134 | zassert_false(fccu_state_check_failsafe(NULL, 100U));
 135 | }
```

**Co robi ten fragment jako całość:** Testuje kluczowe zabezpieczenie przed zerwaniem komunikacji CAN.

- **Linie 81–99 (`test_failsafe_can_timeout`):** Sprawdza 2999 ms (nadal RUNNING), odświeżenie przez `notify_can_rx(3500U)`, 6499 ms (nadal RUNNING), dokładnie 6500 ms (STOPPED + zwrot `true`) oraz brak ponownego wyzwolenia już w STOPPED.
- **Linie 101–115 (`test_failsafe_ignored_outside_running`):** Potwierdza, że w INIT, STARTING i STOPPED timeout 10000 ms nie zmienia stanu i zwraca `false`.
- **Linie 117–127 (`test_failsafe_uint32_wraparound`):** Ustawia czas startu na `UINT32_MAX` - `1000U` (1 sekundę przed przekręceniem po 49,7 dniach!) i sprawdza, że przy t=`1998U` (2999 ms) jeszcze działa, a przy t=`1999U` (dokładnie 3000 ms) wyłącza system!
- **Linie 129–135 (`test_null_pointer_safety`):** Wywołuje każdą funkcję `fccu_state_*` z `NULL` — żadna nie może się zawiesić.

---

### Plik `tests/src/test_fccu_valves.c` — 11 testów zaworu głównego, Anti-Idiot i auto-purge (TIME/VOLTAGE/BOTH) (193 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_valves.c`
>
> - **Po co ten plik istnieje:** Sprawdza wszystkie 9 funkcji modułu `fccu_valves`: wartości domyślne, blokadę purge poza RUNNING, normalizację 5->1, granice 10–500 ms, kompatybilność wsteczną 4B, blokadę retriggera, wraparound, próg <5 V i `NULL`.
> - **Dlaczego napisano go właśnie tak:** Osobny przypadek `test_purge_blocked_outside_running` gwarantuje, że w INIT/STOPPED nie da się otworzyć zaworu przedmuchowego.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Zmiany w logice zaworów mogłyby przypadkiem zepsuć blokadę przedmuchu przy zamkniętym zaworze głównym lub granice 10–500 ms.

#### `tests/src/test_fccu_valves.c` (linie 1–62): Testy 1–4: domyślne nastawy, blokada poza RUNNING, normalizacja i Anti-Idiot 10–500 ms

**Kod źródłowy:** `tests/src/test_fccu_valves.c` (linie 1–62)

```c
   1 | #include <zephyr/ztest.h>
   2 | #include "fccu_valves.h"
   3 | #include "fccu_config.h"
   4 | 
   5 | static fccu_valves_ctx_t ctx;
   6 | 
   7 | static void before_each(void *f) {
   8 |     ARG_UNUSED(f);
   9 |     fccu_valves_init(&ctx);
  10 | }
  11 | 
  12 | ZTEST_SUITE(fccu_valves_tests, NULL, NULL, before_each, NULL, NULL);
  13 | 
  14 | ZTEST(fccu_valves_tests, test_init_defaults) {
  15 | zassert_equal(ctx.main_valve, 0U);
  16 | zassert_equal(ctx.purge_valve, 0U);
  17 | zassert_equal(ctx.purge_mode, PURGE_MODE_TIME);
  18 | zassert_equal(ctx.purge_interval_s, 0U);
  19 | zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_DEFAULT_MS);
  20 | zassert_equal(ctx.purge_voltage_threshold_mv, FCCU_PURGE_VOLTAGE_DEFAULT_MV);
  21 | zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);
  22 | zassert_equal(ctx.last_purge_time_ms, 0U);
  23 | }
  24 | 
  25 | ZTEST(fccu_valves_tests, test_purge_blocked_outside_running) {
  26 | zassert_false(fccu_valves_start_purge(&ctx, false, 0U));
  27 | zassert_equal(ctx.purge_valve, 0U);
  28 | }
  29 | 
  30 | ZTEST(fccu_valves_tests, test_main_valve_normalization_toggle_and_reset) {
  31 | fccu_valves_set_main(&ctx, 5U);
  32 | zassert_equal(ctx.main_valve, 1U);
  33 | 
  34 | fccu_valves_set_main(&ctx, 0U);
  35 | zassert_equal(ctx.main_valve, 0U);
  36 | 
  37 | fccu_valves_toggle_main(&ctx);
  38 | zassert_equal(ctx.main_valve, 1U);
  39 | 
  40 | zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
  41 | zassert_equal(ctx.purge_valve, 1U);
  42 | 
  43 | fccu_valves_reset_outputs(&ctx);
  44 | zassert_equal(ctx.main_valve, 0U);
  45 | zassert_equal(ctx.purge_valve, 0U);
  46 | }
  47 | 
  48 | ZTEST(fccu_valves_tests, test_anti_idiot_duration_bounds) {
  49 | zassert_true(fccu_valves_set_settings(&ctx, 15U, FCCU_PURGE_DURATION_MIN_MS, false, 0U, 0U, 0U));
  50 | zassert_equal(ctx.purge_interval_s, 15U);
  51 | zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MIN_MS);
  52 | 
  53 | zassert_true(fccu_valves_set_settings(&ctx, 20U, FCCU_PURGE_DURATION_MAX_MS, false, 0U, 0U, 0U));
  54 | zassert_equal(ctx.purge_interval_s, 20U);
  55 | zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MAX_MS);
  56 | 
  57 | /* Wartości poza zakresem muszą zostać odrzucone bez nadpisania poprawnego czasu purge */
  58 | zassert_false(fccu_valves_set_settings(&ctx, 25U, FCCU_PURGE_DURATION_MIN_MS - 1U, false, 0U, 0U, 0U));
  59 | zassert_false(fccu_valves_set_settings(&ctx, 25U, FCCU_PURGE_DURATION_MAX_MS + 1U, false, 0U, 0U, 0U));
  60 | zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MAX_MS);
  61 | }
  62 | 
```

**Co robi ten fragment jako całość:** Weryfikuje podstawowe reguły bezpieczeństwa i konfiguracji zaworów.

- **Linie 1–23 (`before_each` + `test_init_defaults`):** Sprawdza wszystkie 8 wartości domyślnych po `fccu_valves_init()`.
- **Linie 25–28 (`test_purge_blocked_outside_running`):** Weryfikuje, że `fccu_valves_start_purge(&ctx, false, 0U)` zwraca `false` i zostawia zawór zamknięty.
- **Linie 30–46 (`test_main_valve_normalization_toggle_and_reset`):** Sprawdza zamianę `5U` → `1U`, przełączanie toggle i zerowanie obu zaworów w `reset_outputs()`.
- **Linie 48–61 (`test_anti_idiot_duration_bounds`):** Akceptuje dokładnie 10 ms i 500 ms, a odrzuca 9 ms i 501 ms bez nadpisania poprawnej wartości.

#### `tests/src/test_fccu_valves.c` (linie 63–122): Testy 5–7: kompatybilność wsteczna, blokada podwójnego otwarcia i strażniki auto-purge

**Kod źródłowy:** `tests/src/test_fccu_valves.c` (linie 63–122)

```c
  63 | ZTEST(fccu_valves_tests, test_settings_voltage_cfg_and_legacy_preservation) {
  64 | /* Ustawienie pełnej konfiguracji z trybem napięciowym */
  65 | zassert_true(fccu_valves_set_settings(&ctx, 30U, 150U, true, PURGE_MODE_VOLTAGE, 19500U, 8U));
  66 | zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
  67 | zassert_equal(ctx.purge_voltage_threshold_mv, 19500U);
  68 | zassert_equal(ctx.purge_voltage_cooldown_s, 8U);
  69 | 
  70 | /* Cooldown == 0 przywraca wartość domyślną; niepoprawny mode (> PURGE_MODE_BOTH) jest ignorowany */
  71 | zassert_true(fccu_valves_set_settings(&ctx, 30U, 150U, true, 99U, 18000U, 0U));
  72 | zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
  73 | zassert_equal(ctx.purge_voltage_threshold_mv, 18000U);
  74 | zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);
  75 | 
  76 | /* Stara 4-bajtowa ramka (has_voltage_cfg == false) zachowuje dotychczasowe nastawy napięciowe */
  77 | zassert_true(fccu_valves_set_settings(&ctx, 12U, 200U, false, PURGE_MODE_TIME, 12345U, 99U));
  78 | zassert_equal(ctx.purge_interval_s, 12U);
  79 | zassert_equal(ctx.purge_duration_ms, 200U);
  80 | zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
  81 | zassert_equal(ctx.purge_voltage_threshold_mv, 18000U);
  82 | zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);
  83 | }
  84 | 
  85 | ZTEST(fccu_valves_tests, test_manual_purge_retrigger_blocked_until_closed) {
  86 | zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
  87 | zassert_equal(ctx.purge_valve, 1U);
  88 | zassert_equal(ctx.last_purge_time_ms, 1000U);
  89 | 
  90 | /* Próba ponownego otwarcia przed zamknięciem -> zablokowana */
  91 | zassert_false(fccu_valves_start_purge(&ctx, true, 1050U));
  92 | zassert_equal(ctx.last_purge_time_ms, 1000U);
  93 | 
  94 | /* Po zamknięciu można otworzyć ponownie */
  95 | fccu_valves_close_purge(&ctx);
  96 | zassert_equal(ctx.purge_valve, 0U);
  97 | zassert_true(fccu_valves_start_purge(&ctx, true, 2000U));
  98 | zassert_equal(ctx.purge_valve, 1U);
  99 | zassert_equal(ctx.last_purge_time_ms, 2000U);
 100 | }
 101 | 
 102 | ZTEST(fccu_valves_tests, test_auto_purge_guards) {
 103 | fccu_valves_set_settings(&ctx, 5U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
 104 | fccu_valves_sync_purge_timer(&ctx, 1000U);
 105 | 
 106 | /* Zamknięty zawór główny -> brak auto-purge */
 107 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 10000U, true, 18000));
 108 | 
 109 | /* Otwarty zawór główny, ale poza RUNNING -> brak auto-purge */
 110 | fccu_valves_set_main(&ctx, 1U);
 111 | zassert_false(fccu_valves_check_auto_purge(&ctx, false, 10000U, true, 18000));
 112 | 
 113 | /* Interwał == 0 w trybie TIME -> auto-purge wyłączony */
 114 | fccu_valves_set_settings(&ctx, 0U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
 115 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 100000U, true, 18000));
 116 | 
 117 | /* Gdy zawór purge jest już otwarty -> brak ponownego wyzwolenia */
 118 | fccu_valves_set_settings(&ctx, 5U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
 119 | zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
 120 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 18000));
 121 | }
 122 | 
```

**Co robi ten fragment jako całość:** Testuje ochronę starych ramek 4B, zakaz ponownego otwarcia podczas trwającego purge i wszystkie 4 blokady auto-purge.

- **Linie 63–83 (`test_settings_voltage_cfg_and_legacy_preservation`):** Sprawdza zapis trybu napięciowego, fallback cooldown==0 → 5 s, ignorowanie trybu 99 oraz zachowanie nastaw napięciowych przy `has_voltage_cfg` == `false`.
- **Linie 85–100 (`test_manual_purge_retrigger_blocked_until_closed`):** Potwierdza, że nie da się uruchomić drugiego purge, dopóki pierwszy nie zostanie zamknięty przez `close_purge()`.
- **Linie 102–121 (`test_auto_purge_guards`):** Sprawdza brak auto-purge gdy: `main_valve`==0, !`is_running`, `interval_s`==0 w TIME lub gdy `purge_valve` już jest otwarty.

#### `tests/src/test_fccu_valves.c` (linie 123–193): Testy 8–11: tryby TIME (z wraparound), VOLTAGE (<5 V, cooldown, próg 0), BOTH i NULL

**Kod źródłowy:** `tests/src/test_fccu_valves.c` (linie 123–193)

```c
 123 | ZTEST(fccu_valves_tests, test_auto_purge_time_mode_and_wraparound) {
 124 | fccu_valves_set_main(&ctx, 1U);
 125 | fccu_valves_set_settings(&ctx, 10U, 200U, true, PURGE_MODE_TIME, 20000U, 5U);
 126 | fccu_valves_sync_purge_timer(&ctx, UINT32_MAX - 4000U);
 127 | 
 128 | /* Minęło 9999 ms (po przepełnieniu uint32_t) -> za wcześnie */
 129 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 5998U, false, 0));
 130 | /* Minęło dokładnie 10000 ms -> wyzwolenie */
 131 | zassert_true(fccu_valves_check_auto_purge(&ctx, true, 5999U, false, 0));
 132 | zassert_equal(ctx.purge_valve, 1U);
 133 | zassert_equal(ctx.last_purge_time_ms, 5999U);
 134 | }
 135 | 
 136 | ZTEST(fccu_valves_tests, test_auto_purge_voltage_mode_conditions) {
 137 | fccu_valves_set_main(&ctx, 1U);
 138 | fccu_valves_set_settings(&ctx, 5U, 150U, true, PURGE_MODE_VOLTAGE, 20000U, 5U);
 139 | fccu_valves_sync_purge_timer(&ctx, 1000U);
 140 | 
 141 | /* Nieważne napięcie z MCU (brak aktualnej ramki 0x104) -> brak wyzwolenia */
 142 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 10000U, false, 18000));
 143 | 
 144 | /* Napięcie powyżej progu nawet po upływie interwału czasowego -> brak wyzwolenia w trybie VOLTAGE */
 145 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 20001));
 146 | 
 147 | /* Napięcie poniżej FCCU_PURGE_VOLTAGE_MIN_VALID_MV (ogniwo wyłączone) -> brak fałszywego purge */
 148 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, FCCU_PURGE_VOLTAGE_MIN_VALID_MV - 1));
 149 | 
 150 | /* Napięcie w zakresie, ale przed upływem cooldownu (4999 ms < 5000 ms) -> za wcześnie */
 151 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 5999U, true, 20000));
 152 | 
 153 | /* Dokładnie na progu i dokładnie po cooldownie (5000 ms) -> wyzwolenie */
 154 | zassert_true(fccu_valves_check_auto_purge(&ctx, true, 6000U, true, 20000));
 155 | zassert_equal(ctx.purge_valve, 1U);
 156 | fccu_valves_close_purge(&ctx);
 157 | 
 158 | /* Dolna granica ważności napięcia (dokładnie FCCU_PURGE_VOLTAGE_MIN_VALID_MV) po cooldownie -> wyzwolenie */
 159 | zassert_true(fccu_valves_check_auto_purge(&ctx, true, 11000U, true, FCCU_PURGE_VOLTAGE_MIN_VALID_MV));
 160 | fccu_valves_close_purge(&ctx);
 161 | 
 162 | /* Próg 0 mV wyłącza przedmuch napięciowy */
 163 | fccu_valves_set_settings(&ctx, 5U, 150U, true, PURGE_MODE_VOLTAGE, 0U, 5U);
 164 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 10000));
 165 | }
 166 | 
 167 | ZTEST(fccu_valves_tests, test_auto_purge_both_mode_triggers_on_either) {
 168 | fccu_valves_set_main(&ctx, 1U);
 169 | fccu_valves_set_settings(&ctx, 20U, 150U, true, PURGE_MODE_BOTH, 20000U, 5U);
 170 | fccu_valves_sync_purge_timer(&ctx, 1000U);
 171 | 
 172 | /* Wyzwolenie od spadku napięcia po cooldownie (6000 ms), zanim upłynie interwał czasowy 20 s */
 173 | zassert_true(fccu_valves_check_auto_purge(&ctx, true, 6000U, true, 19000));
 174 | zassert_equal(ctx.purge_valve, 1U);
 175 | fccu_valves_close_purge(&ctx);
 176 | 
 177 | /* Napięcie wróciło powyżej progu -> po 19999 ms jeszcze nie, po 20000 ms wyzwala timer */
 178 | zassert_false(fccu_valves_check_auto_purge(&ctx, true, 25999U, true, 24000));
 179 | zassert_true(fccu_valves_check_auto_purge(&ctx, true, 26000U, true, 24000));
 180 | zassert_equal(ctx.purge_valve, 1U);
 181 | }
 182 | 
 183 | ZTEST(fccu_valves_tests, test_null_pointer_safety) {
 184 | fccu_valves_init(NULL);
 185 | fccu_valves_reset_outputs(NULL);
 186 | fccu_valves_sync_purge_timer(NULL, 100U);
 187 | fccu_valves_set_main(NULL, 1U);
 188 | fccu_valves_toggle_main(NULL);
 189 | zassert_false(fccu_valves_set_settings(NULL, 10U, 100U, true, PURGE_MODE_TIME, 20000U, 5U));
 190 | zassert_false(fccu_valves_start_purge(NULL, true, 100U));
 191 | fccu_valves_close_purge(NULL);
 192 | zassert_false(fccu_valves_check_auto_purge(NULL, true, 10000U, true, 18000));
 193 | }
```

**Co robi ten fragment jako całość:** Pełne pokrycie wszystkich trybów automatycznego przedmuchu.

- **Linie 123–134 (`test_auto_purge_time_mode_and_wraparound`):** Sprawdza wyzwalanie co 10 s przez granicę `UINT32_MAX` (9999 ms → nie, 10000 ms → tak).
- **Linie 136–165 (`test_auto_purge_voltage_mode_conditions`):** Weryfikuje 6 warunków: brak ważnej ramki `0x104`, napięcie powyżej progu, napięcie poniżej 5000 mV (ochrona wyłączonego ogniwa!), przed cooldownem (4999 ms), dokładnie na progu i dolnej granicy 5000 mV po cooldownie oraz wyłączenie progiem 0 mV.
- **Linie 167–181 (`test_auto_purge_both_mode_triggers_on_either`):** Sprawdza, że tryb BOTH wyzwala zarówno od spadku napięcia (po cooldownie), jak i od upływu interwału czasowego.
- **Linie 183–193 (`test_null_pointer_safety`):** Weryfikuje wszystkie 9 funkcji modułu dla wskaźnika `NULL`.

---

### Plik `tests/src/test_fccu_fan.c` — 11 testów wentylatora: PWM, histereza, PID (P/I/D + anti-windup) i awaria NTC (235 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_fan.c`
>
> - **Po co ten plik istnieje:** Weryfikuje każdą ścieżkę w `src/core/fccu_fan.c`: przycinanie >100%, stop/resume, zachowanie nastaw ręcznych w trybie auto, blokadę poza RUNNING, histerezę, awarię NTC (100% w auto, brak wymuszenia w MANUAL), człon D i anti-windup w PID oraz `NULL`.
> - **Dlaczego napisano go właśnie tak:** Dokładne sprawdzenie matematyki PID (np. Krok 1: P=20+D=16=36%, Krok 2: 20%, Krok 3: P=5+D=-12 → clamp 0%) eliminuje błędy znaków i rzutowania.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Błąd w PID lub histerezie mógłby prowadzić do przegrzania ogniwa.

#### `tests/src/test_fccu_fan.c` (linie 1–95): Testy 1–4: domyślne wartości, clamp 101->100, manual stop/resume i tryb auto

**Kod źródłowy:** `tests/src/test_fccu_fan.c` (linie 1–95)

```c
   1 | #include <zephyr/ztest.h>
   2 | #include "fccu_fan.h"
   3 | #include "fccu_config.h"
   4 | 
   5 | static fccu_fan_ctx_t ctx;
   6 | 
   7 | static void before_each(void *f) {
   8 |     ARG_UNUSED(f);
   9 |     fccu_fan_init(&ctx);
  10 | }
  11 | 
  12 | ZTEST_SUITE(fccu_fan_tests, NULL, NULL, before_each, NULL, NULL);
  13 | 
  14 | ZTEST(fccu_fan_tests, test_init_defaults) {
  15 | zassert_equal(ctx.mode, FAN_MODE_MANUAL);
  16 | zassert_equal(ctx.state, 0U);
  17 | zassert_equal(ctx.duty, 0U);
  18 | zassert_equal(ctx.manual_state, 0U);
  19 | zassert_equal(ctx.manual_duty, 0U);
  20 | zassert_equal(ctx.p_gain, 0U);
  21 | zassert_equal(ctx.i_gain, 0U);
  22 | zassert_equal(ctx.d_gain, 0U);
  23 | zassert_equal(ctx.pid_integral, 0);
  24 | zassert_equal(ctx.pid_prev_error, 0);
  25 | }
  26 | 
  27 | ZTEST(fccu_fan_tests, test_clamp_duty_upper_bound) {
  28 | zassert_equal(fccu_fan_clamp_duty(0U), 0U);
  29 | zassert_equal(fccu_fan_clamp_duty(55U), 55U);
  30 | zassert_equal(fccu_fan_clamp_duty(100U), 100U);
  31 | zassert_equal(fccu_fan_clamp_duty(101U), 100U);
  32 | zassert_equal(fccu_fan_clamp_duty(255U), FCCU_FAN_DUTY_MAX_PCT);
  33 | }
  34 | 
  35 | ZTEST(fccu_fan_tests, test_manual_duty_stop_and_resume) {
  36 | fccu_fan_set_manual_duty(&ctx, 1U, 65U);
  37 | zassert_equal(ctx.manual_state, 1U);
  38 | zassert_equal(ctx.manual_duty, 65U);
  39 | zassert_equal(ctx.state, 1U);
  40 | zassert_equal(ctx.duty, 65U);
  41 | 
  42 | /* Saturacja wypełnienia > 100% */
  43 | fccu_fan_set_manual_duty(&ctx, 1U, 140U);
  44 | zassert_equal(ctx.manual_duty, FCCU_FAN_DUTY_MAX_PCT);
  45 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
  46 | 
  47 | /* on=1 z duty=0 traktowane jako wyłączony */
  48 | fccu_fan_set_manual_duty(&ctx, 1U, 0U);
  49 | zassert_equal(ctx.manual_state, 0U);
  50 | zassert_equal(ctx.manual_duty, 0U);
  51 | zassert_equal(ctx.state, 0U);
  52 | zassert_equal(ctx.duty, 0U);
  53 | 
  54 | /* on=0 z niezerowym duty również wyłącza */
  55 | fccu_fan_set_manual_duty(&ctx, 0U, 80U);
  56 | zassert_equal(ctx.manual_state, 0U);
  57 | zassert_equal(ctx.manual_duty, 0U);
  58 | zassert_equal(ctx.state, 0U);
  59 | zassert_equal(ctx.duty, 0U);
  60 | 
  61 | /* Stop zeruje aktywne wyjście, ale resume odtwarza zapisaną nastawę ręczną */
  62 | fccu_fan_set_manual_duty(&ctx, 1U, 40U);
  63 | fccu_fan_stop(&ctx);
  64 | zassert_equal(ctx.state, 0U);
  65 | zassert_equal(ctx.duty, 0U);
  66 | zassert_equal(ctx.manual_state, 1U);
  67 | zassert_equal(ctx.manual_duty, 40U);
  68 | 
  69 | fccu_fan_resume(&ctx);
  70 | zassert_equal(ctx.state, 1U);
  71 | zassert_equal(ctx.duty, 40U);
  72 | 
  73 | /* Skrót fccu_fan_set_manual ustawia 100% lub 0% */
  74 | fccu_fan_set_manual(&ctx, 1U);
  75 | zassert_equal(ctx.state, 1U);
  76 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
  77 | }
  78 | 
  79 | ZTEST(fccu_fan_tests, test_manual_duty_stored_without_overwriting_auto_mode) {
  80 | fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);
  81 | fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_ON_TEMP_C);
  82 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
  83 | 
  84 | /* Zmiana nastawy ręcznej w trybie LINEAR nie nadpisuje aktywnego wyjścia */
  85 | fccu_fan_set_manual_duty(&ctx, 1U, 30U);
  86 | zassert_equal(ctx.manual_state, 1U);
  87 | zassert_equal(ctx.manual_duty, 30U);
  88 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
  89 | 
  90 | /* Po powrocie do trybu MANUAL nastawa zostaje odtworzona */
  91 | fccu_fan_set_settings(&ctx, FAN_MODE_MANUAL, 0U, 0U, 0U);
  92 | zassert_equal(ctx.state, 1U);
  93 | zassert_equal(ctx.duty, 30U);
  94 | }
  95 | 
```

**Co robi ten fragment jako całość:** Testuje ręczne sterowanie i przełączanie między trybami.

- **Linie 1–33 (`before_each`, `test_init_defaults`, `test_clamp_duty_upper_bound`):** Weryfikuje wyzerowanie po init i przycinanie `101U`/`255U` → `100U`.
- **Linie 35–77 (`test_manual_duty_stop_and_resume`):** Sprawdza saturację 140%->100%, przypadki on=1/duty=0 i on=0/duty=80, zachowanie 40% przez `stop()`->`resume()` oraz skrót `set_manual(1)`->100%.
- **Linie 79–94 (`test_manual_duty_stored_without_overwriting_auto_mode`):** Potwierdza, że zmiana nastawy ręcznej podczas pracy LINEAR nie psuje aktywnych 100%, ale uaktywnia się po powrocie do MANUAL.

#### `tests/src/test_fccu_fan.c` (linie 96–171): Testy 5–8: blokada poza RUNNING, histereza + powrót z błędu NTC, MANUAL vs NTC, PID anti-windup

**Kod źródłowy:** `tests/src/test_fccu_fan.c` (linie 96–171)

```c
  96 | ZTEST(fccu_fan_tests, test_step_ignored_when_not_running) {
  97 | fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);
  98 | 
  99 | fccu_fan_step(&ctx, false, true, 50U);
 100 | zassert_equal(ctx.state, 0U);
 101 | zassert_equal(ctx.duty, 0U);
 102 | 
 103 | /* Poza RUNNING nawet błąd NTC nie uruchamia wentylatora */
 104 | fccu_fan_step(&ctx, false, false, 0U);
 105 | zassert_equal(ctx.state, 0U);
 106 | zassert_equal(ctx.duty, 0U);
 107 | }
 108 | 
 109 | ZTEST(fccu_fan_tests, test_linear_hysteresis_and_ntc_recovery) {
 110 | fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);
 111 | 
 112 | /* Start ze stanu wyłączonego: w strefie histerezy (32 C) pozostaje 0% */
 113 | fccu_fan_step(&ctx, true, true, 32U);
 114 | zassert_equal(ctx.state, 0U);
 115 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);
 116 | 
 117 | /* Przekroczenie progu włączenia (35 C) -> 100% */
 118 | fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_ON_TEMP_C);
 119 | zassert_equal(ctx.state, 1U);
 120 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 121 | 
 122 | /* W strefie histerezy (32 C) wentylator utrzymuje 100% */
 123 | fccu_fan_step(&ctx, true, true, 32U);
 124 | zassert_equal(ctx.state, 1U);
 125 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 126 | 
 127 | /* Spadek do progu wyłączenia (30 C) -> 0% */
 128 | fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_OFF_TEMP_C);
 129 | zassert_equal(ctx.state, 0U);
 130 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);
 131 | 
 132 | /* Błąd NTC -> awaryjne 100%, a po odzyskaniu poprawnego odczytu (28 C) -> powrót do 0% */
 133 | fccu_fan_step(&ctx, true, false, 0U);
 134 | zassert_equal(ctx.state, 1U);
 135 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 136 | 
 137 | fccu_fan_step(&ctx, true, true, 28U);
 138 | zassert_equal(ctx.state, 0U);
 139 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);
 140 | }
 141 | 
 142 | ZTEST(fccu_fan_tests, test_manual_mode_ignores_ntc_error) {
 143 | fccu_fan_set_manual_duty(&ctx, 1U, 45U);
 144 | 
 145 | fccu_fan_step(&ctx, true, false, 0U);
 146 | zassert_equal(ctx.state, 1U);
 147 | zassert_equal(ctx.duty, 45U);
 148 | }
 149 | 
 150 | ZTEST(fccu_fan_tests, test_pid_and_anti_windup) {
 151 | fccu_fan_set_settings(&ctx, FAN_MODE_PID, 10U, 2U, 0U);
 152 | 
 153 | /* error = 5 -> P=50, I=10 -> 60% */
 154 | fccu_fan_step(&ctx, true, true, 35U);
 155 | zassert_equal(ctx.state, 1U);
 156 | zassert_equal(ctx.duty, 60U);
 157 | zassert_equal(ctx.pid_integral, 5);
 158 | 
 159 | /* Nasycenie przy 50 C -> 100%, anti-windup blokuje przyrost całki */
 160 | fccu_fan_step(&ctx, true, true, 50U);
 161 | zassert_equal(ctx.state, 1U);
 162 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 163 | zassert_equal(ctx.pid_integral, 5);
 164 | 
 165 | /* Spadek poniżej setpointu zeruje całkę i wyjście */
 166 | fccu_fan_step(&ctx, true, true, 25U);
 167 | zassert_equal(ctx.state, 0U);
 168 | zassert_equal(ctx.duty, 0U);
 169 | zassert_equal(ctx.pid_integral, 0);
 170 | }
 171 | 
```

**Co robi ten fragment jako całość:** Weryfikuje kluczowe zachowania termiczne i ochronę przed przegrzaniem.

- **Linie 96–107 (`test_step_ignored_when_not_running`):** Poza RUNNING nawet awaria NTC nie włącza wentylatora.
- **Linie 109–140 (`test_linear_hysteresis_and_ntc_recovery`):** Przechodzi pełną pętlę histerezy 32°`C(0%)` → 35°`C(100%)` → 32°`C(100%)` → 30°`C(0%)` → błąd `NTC(100%)` → powrót 28°`C(0%)`.
- **Linie 142–148 (`test_manual_mode_ignores_ntc_error`):** W trybie ręcznym błąd NTC nie nadpisuje nastawionych 45%.
- **Linie 150–170 (`test_pid_and_anti_windup`):** Sprawdza 35°C → 60% (całka=5), nasycenie przy 50°C → 100% bez wzrostu całki (nadal 5 — anti-windup!), oraz spadek do 25°C → 0% i całka=0.

#### `tests/src/test_fccu_fan.c` (linie 172–235): Testy 9–11: człon D w PID + fail-safe NTC, zmiana trybu i NULL

**Kod źródłowy:** `tests/src/test_fccu_fan.c` (linie 172–235)

```c
 172 | ZTEST(fccu_fan_tests, test_pid_derivative_term_and_ntc_failsafe) {
 173 | fccu_fan_set_settings(&ctx, FAN_MODE_PID, 5U, 0U, 4U);
 174 | 
 175 | /* Krok 1: error = 4, prev = 0 -> P=20, D=16 -> 36% */
 176 | fccu_fan_step(&ctx, true, true, 34U);
 177 | zassert_equal(ctx.duty, 36U);
 178 | zassert_equal(ctx.state, 1U);
 179 | zassert_equal(ctx.pid_prev_error, 4);
 180 | 
 181 | /* Krok 2: error = 4, prev = 4 -> P=20, D=0 -> 20% */
 182 | fccu_fan_step(&ctx, true, true, 34U);
 183 | zassert_equal(ctx.duty, 20U);
 184 | zassert_equal(ctx.state, 1U);
 185 | 
 186 | /* Krok 3: gwałtowny spadek temp (error = 1, prev = 4) -> P=5, D=-12 -> -7 -> odcięcie do 0% */
 187 | fccu_fan_step(&ctx, true, true, 31U);
 188 | zassert_equal(ctx.duty, 0U);
 189 | zassert_equal(ctx.state, 0U);
 190 | zassert_equal(ctx.pid_integral, 0);
 191 | zassert_equal(ctx.pid_prev_error, 1);
 192 | 
 193 | /* Błąd NTC w PID -> 100% i wyzerowanie całki oraz poprzedniego błędu */
 194 | fccu_fan_step(&ctx, true, false, 0U);
 195 | zassert_equal(ctx.state, 1U);
 196 | zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 197 | zassert_equal(ctx.pid_integral, 0);
 198 | zassert_equal(ctx.pid_prev_error, 0);
 199 | }
 200 | 
 201 | ZTEST(fccu_fan_tests, test_invalid_mode_and_pid_reset_on_mode_change) {
 202 | /* Uruchom PID i nabij całkę */
 203 | fccu_fan_set_settings(&ctx, FAN_MODE_PID, 5U, 2U, 1U);
 204 | fccu_fan_step(&ctx, true, true, 35U);
 205 | zassert_true(ctx.pid_integral > 0);
 206 | zassert_equal(ctx.pid_prev_error, 5);
 207 | 
 208 | /* Aktualizacja samych nastaw w tym samym trybie PID nie zeruje całki */
 209 | fccu_fan_set_settings(&ctx, FAN_MODE_PID, 6U, 3U, 2U);
 210 | zassert_equal(ctx.mode, FAN_MODE_PID);
 211 | zassert_equal(ctx.p_gain, 6U);
 212 | zassert_equal(ctx.i_gain, 3U);
 213 | zassert_equal(ctx.d_gain, 2U);
 214 | zassert_true(ctx.pid_integral > 0);
 215 | 
 216 | /* Nieprawidłowy tryb (np. 3) ma zostać zignorowany */
 217 | fccu_fan_set_settings(&ctx, 3U, 5U, 2U, 1U);
 218 | zassert_equal(ctx.mode, FAN_MODE_PID);
 219 | 
 220 | /* Zmiana trybu na MANUAL ma wyzerować całkę i poprzedni błąd */
 221 | fccu_fan_set_settings(&ctx, FAN_MODE_MANUAL, 5U, 2U, 1U);
 222 | zassert_equal(ctx.mode, FAN_MODE_MANUAL);
 223 | zassert_equal(ctx.pid_integral, 0);
 224 | zassert_equal(ctx.pid_prev_error, 0);
 225 | }
 226 | 
 227 | ZTEST(fccu_fan_tests, test_null_pointer_safety) {
 228 | fccu_fan_init(NULL);
 229 | fccu_fan_stop(NULL);
 230 | fccu_fan_resume(NULL);
 231 | fccu_fan_set_settings(NULL, FAN_MODE_PID, 1U, 1U, 1U);
 232 | fccu_fan_set_manual(NULL, 1U);
 233 | fccu_fan_set_manual_duty(NULL, 1U, 50U);
 234 | fccu_fan_step(NULL, true, true, 35U);
 235 | }
```

**Co robi ten fragment jako całość:** Testuje pełną dynamikę różniczkową PID i obsługę błędnych trybów.

- **Linie 172–199 (`test_pid_derivative_term_and_ntc_failsafe`):** Weryfikuje dodatnią pochodną (36%), zerową (20%), ujemną przy spadku temperatury (-7 → clamp 0%) oraz błąd NTC w PID → 100% i wyzerowanie całki.
- **Linie 201–225 (`test_invalid_mode_and_pid_reset_on_mode_change`):** Sprawdza, że strojenie P/I/D w tym samym trybie PID zachowuje całkę, błędny tryb 3 jest ignorowany, a przejście na MANUAL zeruje całkę i `prev_error`.
- **Linie 227–235 (`test_null_pointer_safety`):** Chroni wszystkie 7 funkcji przed `NULL`.

---

### Plik `tests/src/test_fccu_flow.c` — 7 testów przepływomierza: okres [us], objętość [0,001 Ln], zaokrąglenia i saturacja (111 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_flow.c`
>
> - **Po co ten plik istnieje:** Weryfikuje nową szybką ścieżkę `0x507`/`0x506` oraz klasyczną 1-sekundową wraz z brakiem przepełnień dla skrajnych wartości.
> - **Dlaczego napisano go właśnie tak:** Testuje dokładnie zaokrąglanie w dół (5454 → 545) i w górę (4615 → 462) oraz minimalny okres 1 us bez przepełnienia.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Błąd w mnożniku lub skali zafałszowałby pomiar zużycia wodoru w zawodach.

#### `tests/src/test_fccu_flow.c` (linie 1–55): Testy 1–4: init, calc_x100, calc_x1000 z okresu [us] i objętość x1000

**Kod źródłowy:** `tests/src/test_fccu_flow.c` (linie 1–55)

```c
   1 | #include <zephyr/ztest.h>
   2 | #include "fccu_flow.h"
   3 | 
   4 | static fccu_flow_ctx_t ctx;
   5 | 
   6 | static void before_each(void *f) {
   7 |     ARG_UNUSED(f);
   8 |     fccu_flow_init(&ctx);
   9 | }
  10 | 
  11 | ZTEST_SUITE(fccu_flow_tests, NULL, NULL, before_each, NULL, NULL);
  12 | 
  13 | ZTEST(fccu_flow_tests, test_init_defaults) {
  14 | zassert_equal(ctx.current_flow_x100, 0U);
  15 | zassert_equal(ctx.current_flow_x1000, 0U);
  16 | zassert_equal(ctx.total_volume_x1000, 0U);
  17 | zassert_equal(ctx.total_volume_consumed_ln, 0U);
  18 | zassert_equal(ctx.total_pulses, 0ULL);
  19 | }
  20 | 
  21 | ZTEST(fccu_flow_tests, test_flow_calc_x100_and_saturation) {
  22 | zassert_equal(fccu_flow_calc_x100(0U), 0U);
  23 | zassert_equal(fccu_flow_calc_x100(100U), 600U);
  24 | zassert_equal(fccu_flow_calc_x100(250U), 1500U);
  25 | /* Ochrona przed przepełnieniem uint16_t */
  26 | zassert_equal(fccu_flow_calc_x100(50000U), UINT16_MAX);
  27 | }
  28 | 
  29 | ZTEST(fccu_flow_tests, test_flow_calc_x1000_from_period_us) {
  30 | /* Brak przepływu (period == 0) */
  31 | zassert_equal(fccu_flow_calc_x1000_from_period_us(0U), 0U);
  32 | 
  33 | /* 1 Hz (okres 1 s = 1 000 000 us) przy K=1000 -> 0.060 Ln/min (60) */
  34 | zassert_equal(fccu_flow_calc_x1000_from_period_us(1000000U), 60U);
  35 | 
  36 | /* 100 Hz (okres 10 ms = 10 000 us) -> 6.000 Ln/min (6000) */
  37 | zassert_equal(fccu_flow_calc_x1000_from_period_us(10000U), 6000U);
  38 | 
  39 | /* 1000 Hz (okres 1 ms = 1 000 us) -> 60.000 Ln/min (60000) */
  40 | zassert_equal(fccu_flow_calc_x1000_from_period_us(1000U), 60000U);
  41 | 
  42 | /* Minimalny okres 1 us -> 60 000.000 Ln/min bez przepełnienia */
  43 | zassert_equal(fccu_flow_calc_x1000_from_period_us(1U), 60000000U);
  44 | }
  45 | 
  46 | ZTEST(fccu_flow_tests, test_volume_calc_x1000_and_saturation) {
  47 | zassert_equal(fccu_flow_calc_volume_x1000(0ULL), 0U);
  48 | zassert_equal(fccu_flow_calc_volume_x1000(1ULL), 1U);
  49 | zassert_equal(fccu_flow_calc_volume_x1000(1234ULL), 1234U);
  50 | 
  51 | /* Ochrona przed przepełnieniem uint32_t */
  52 | uint64_t overflow_pulses = (uint64_t)UINT32_MAX + 500ULL;
  53 | zassert_equal(fccu_flow_calc_volume_x1000(overflow_pulses), UINT32_MAX);
  54 | }
  55 | 
```

**Co robi ten fragment jako całość:** Sprawdza czyste wzory obliczeniowe i saturację na granicach typów.

- **Linie 1–27 (`before_each`, `test_init_defaults`, `test_flow_calc_x100_and_saturation`):** Weryfikuje zerowanie oraz 100 Hz → 600, 250 Hz → 1500, 50000 Hz → `UINT16_MAX`.
- **Linie 29–44 (`test_flow_calc_x1000_from_period_us`):** Sprawdza 0 us → 0, 1 s (1 Hz) → 60 (0,060 Ln/min), 10 ms (100 Hz) → 6000, 1 ms (1000 Hz) → 60000 oraz 1 us → 60 000 000.
- **Linie 46–54 (`test_volume_calc_x1000_and_saturation`):** Sprawdza 1 impuls = 1 mLn (0,001 Ln) oraz saturację powyżej `UINT32_MAX`.

#### `tests/src/test_fccu_flow.c` (linie 56–111): Testy 5–7: update_1s + reset, update_fast (zaokrąglenia i zero) oraz NULL

**Kod źródłowy:** `tests/src/test_fccu_flow.c` (linie 56–111)

```c
  56 | ZTEST(fccu_flow_tests, test_update_1s_accumulation_and_reset) {
  57 | /* 100 imp/s -> 6.00 Ln/min (600 / 6000), objętość 0.100 Ln (100 / 10) */
  58 | fccu_flow_update_1s(&ctx, 100U);
  59 | zassert_equal(ctx.total_pulses, 100ULL);
  60 | zassert_equal(ctx.current_flow_x100, 600U);
  61 | zassert_equal(ctx.current_flow_x1000, 6000U);
  62 | zassert_equal(ctx.total_volume_x1000, 100U);
  63 | zassert_equal(ctx.total_volume_consumed_ln, 10U);
  64 | 
  65 | fccu_flow_update_1s(&ctx, 155U);
  66 | zassert_equal(ctx.total_pulses, 255ULL);
  67 | zassert_equal(ctx.total_volume_x1000, 255U);
  68 | zassert_equal(ctx.total_volume_consumed_ln, 25U);
  69 | 
  70 | /* Reset zeruje objętość i impulsy, nie kasując bieżącego przepływu */
  71 | fccu_flow_reset_volume(&ctx);
  72 | zassert_equal(ctx.total_pulses, 0ULL);
  73 | zassert_equal(ctx.total_volume_x1000, 0U);
  74 | zassert_equal(ctx.total_volume_consumed_ln, 0U);
  75 | zassert_equal(ctx.current_flow_x100, 930U);
  76 | }
  77 | 
  78 | ZTEST(fccu_flow_tests, test_update_fast_rounding_and_saturation) {
  79 | /* period = 11000 us -> flow_x1000 = 5454 -> zaokrąglenie w dół: (5454+5)/10 = 545 */
  80 | fccu_flow_update_fast(&ctx, 11000U, 1000ULL);
  81 | zassert_equal(ctx.total_pulses, 1000ULL);
  82 | zassert_equal(ctx.current_flow_x1000, 5454U);
  83 | zassert_equal(ctx.current_flow_x100, 545U);
  84 | zassert_equal(ctx.total_volume_x1000, 1000U);
  85 | zassert_equal(ctx.total_volume_consumed_ln, 100U);
  86 | 
  87 | /* period = 13000 us -> flow_x1000 = 4615 -> zaokrąglenie w górę: (4615+5)/10 = 462 */
  88 | fccu_flow_update_fast(&ctx, 13000U, 1235ULL);
  89 | zassert_equal(ctx.current_flow_x1000, 4615U);
  90 | zassert_equal(ctx.current_flow_x100, 462U);
  91 | zassert_equal(ctx.total_volume_x1000, 1235U);
  92 | zassert_equal(ctx.total_volume_consumed_ln, 123U);
  93 | 
  94 | /* Bardzo krótki okres (50 us) -> flow_x1000 = 1 200 000, a flow_x100 nasyca się do UINT16_MAX */
  95 | fccu_flow_update_fast(&ctx, 50U, 2000ULL);
  96 | zassert_equal(ctx.current_flow_x1000, 1200000U);
  97 | zassert_equal(ctx.current_flow_x100, UINT16_MAX);
  98 | 
  99 | /* Brak przepływu (period == 0) zeruje bieżący przepływ, zachowując sumaryczną objętość */
 100 | fccu_flow_update_fast(&ctx, 0U, 2000ULL);
 101 | zassert_equal(ctx.current_flow_x1000, 0U);
 102 | zassert_equal(ctx.current_flow_x100, 0U);
 103 | zassert_equal(ctx.total_volume_x1000, 2000U);
 104 | }
 105 | 
 106 | ZTEST(fccu_flow_tests, test_null_pointer_safety) {
 107 | fccu_flow_init(NULL);
 108 | fccu_flow_reset_volume(NULL);
 109 | fccu_flow_update_1s(NULL, 100U);
 110 | fccu_flow_update_fast(NULL, 10000U, 500ULL);
 111 | }
```

**Co robi ten fragment jako całość:** Weryfikuje pełną aktualizację struktury `fccu_flow_ctx_t`.

- **Linie 56–76 (`test_update_1s_accumulation_and_reset`):** Sprawdza kumulację impulsów i to, że `reset_volume()` zeruje objętość bez kasowania `current_flow_x100`.
- **Linie 78–104 (`test_update_fast_rounding_and_saturation`):** Sprawdza zaokrąglenie w dół (5454 → 545), w górę (4615 → 462), saturację x100 do `UINT16_MAX` przy 50 us oraz zerowanie przepływu przy zachowaniu objętości, gdy period == 0.
- **Linie 106–111 (`test_null_pointer_safety`):** Chroni 4 funkcje przed `NULL`.

---

### Plik `tests/src/test_fccu_scaling.c` — 6 testów przeliczników: dzielniki, ciśnienia LP i HP (350 bar), prąd i krzywa NTC x11 (104 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_scaling.c`
>
> - **Po co ten plik istnieje:** Weryfikuje wszystkie funkcje z `src/core/fccu_scaling.h` — w tym wysokie ciśnienie HP bez przepełnienia oraz 6 punktów kalibracyjnych termistora NTC 1 kΩ (30/35/40/50/80°C + zwarcie 200°C + błąd >= 3070 mV).
> - **Dlaczego napisano go właśnie tak:** Ponieważ `calc_fc_temp_x100()` jest wspólna dla firmware'u i testów, te testy wprost potwierdzają poprawność obliczeń temperatury na płytce!
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Pomyłka w dzielniku rezystorów albo równaniu NTC pozostałaby niewykryta aż do podłączenia prawdziwych czujników.

#### `tests/src/test_fccu_scaling.c` (linie 1–60): Testy 1–4: dzielniki, napięcie stosu, ciśnienie LP (0–10 bar), HP (0–350 bar) i prąd

**Kod źródłowy:** `tests/src/test_fccu_scaling.c` (linie 1–60)

```c
   1 | #include <zephyr/ztest.h>
   2 | #include "fccu_config.h"
   3 | #include "core/fccu_scaling.h"
   4 | 
   5 | ZTEST_SUITE(fccu_scaling_tests, NULL, NULL, NULL, NULL, NULL);
   6 | 
   7 | ZTEST(fccu_scaling_tests, test_divider_and_voltage) {
   8 | /* Dzielnik 10k/15k: V_in = V_adc * 5 / 3 */
   9 | zassert_equal(scale_div_10k_15k_mv(0), 0);
  10 | zassert_equal(scale_div_10k_15k_mv(1500), 2500);
  11 | zassert_equal(scale_div_10k_15k_mv(3000), 5000);
  12 | 
  13 | /* Napięcie stosu FC_V: V_in = V_adc * 121 / 43, wynik w [V * 100] */
  14 | zassert_equal(calc_fc_voltage_x100(0), 0);
  15 | zassert_equal(calc_fc_voltage_x100(4300), 1210); /* 12.10 V */
  16 | zassert_equal(calc_fc_voltage_x100(8600), 2420); /* 24.20 V */
  17 | }
  18 | 
  19 | ZTEST(fccu_scaling_tests, test_lp_pressure_bounds_midpoint_and_guards) {
  20 | /* Ujemny odczyt, poniżej i na progu min (V_in <= 500 mV -> V_adc <= 300 mV) */
  21 | zassert_equal(calc_pressure_x100(-100, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);
  22 | zassert_equal(calc_pressure_x100(200, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);
  23 | zassert_equal(calc_pressure_x100(300, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);
  24 | 
  25 | /* Środek zakresu (V_adc = 1500 mV -> V_in = 2500 mV -> 5.00 bar) */
  26 | zassert_equal(calc_pressure_x100(1500, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 500U);
  27 | 
  28 | /* Na progu i powyżej max (V_in >= 4500 mV -> V_adc >= 2700 mV) */
  29 | zassert_equal(calc_pressure_x100(2700, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 1000U);
  30 | zassert_equal(calc_pressure_x100(3000, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 1000U);
  31 | 
  32 | /* Ochrona przed błędną konfiguracją zakresu (brak dzielenia przez zero) */
  33 | zassert_equal(calc_pressure_x100(1500, 4500, 4500, 1000), 0U);
  34 | zassert_equal(calc_pressure_x100(1500, 4500, 500, 1000), 0U);
  35 | zassert_equal(calc_pressure_x100(1500, 500, 4500, 0), 0U);
  36 | }
  37 | 
  38 | ZTEST(fccu_scaling_tests, test_hp_pressure_full_range_without_overflow) {
  39 | /* Dolna granica (0.00 bar) */
  40 | zassert_equal(calc_pressure_x100(300, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 0U);
  41 | 
  42 | /* Środek zakresu (V_adc = 1500 mV -> V_in = 2500 mV -> 175.00 bar) */
  43 | zassert_equal(calc_pressure_x100(1500, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 17500U);
  44 | 
  45 | /* Górna granica i saturacja (350.00 bar) */
  46 | zassert_equal(calc_pressure_x100(2700, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 35000U);
  47 | zassert_equal(calc_pressure_x100(3100, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 35000U);
  48 | }
  49 | 
  50 | ZTEST(fccu_scaling_tests, test_fc_current_zero_pos_neg) {
  51 | /* 0 A przy V_in = 2500 mV (V_adc = 1500 mV) */
  52 | zassert_equal(calc_fc_current_x100(1500), 0);
  53 | 
  54 | /* +10.00 A przy V_in = 3500 mV (V_adc = 2100 mV) */
  55 | zassert_equal(calc_fc_current_x100(2100), 1000);
  56 | 
  57 | /* -10.00 A przy V_in = 1500 mV (V_adc = 900 mV) */
  58 | zassert_equal(calc_fc_current_x100(900), -1000);
  59 | }
  60 | 
```

**Co robi ten fragment jako całość:** Weryfikuje dokładność liniowego skalowania i brak dzielenia przez zero.

- **Linie 7–17 (`test_divider_and_voltage`):** Sprawdza dzielnik 5/3 (1500 → 2500 mV) oraz napięcie `FC_V` (4300 mV → 12,10 V = 1210).
- **Linie 19–36 (`test_lp_pressure_bounds_midpoint_and_guards`):** Sprawdza ujemny odczyt, dolny próg (300 mV → 0), środek (1500 mV → 5,00 bar), maksimum (2700 mV → 10,00 bar) oraz ochronę przed błędnym zakresem (`mv_max` <= `mv_min`).
- **Linie 38–48 (`test_hp_pressure_full_range_without_overflow`):** Potwierdza pełny zakres butli 350,00 bar (środek 175,00 bar = 17500, góra 350,00 bar = 35000) bez przepełnienia.
- **Linie 50–59 (`test_fc_current_zero_pos_neg`):** Sprawdza 0 A (1500 mV), +10,00 A (2100 mV) i -10,00 A (900 mV).

#### `tests/src/test_fccu_scaling.c` (linie 61–104): Testy 5–6: walidacja zakresu NTC (0, 3070) mV i punkty krzywej NTC ze wzmocnieniem 11x

**Kod źródłowy:** `tests/src/test_fccu_scaling.c` (linie 61–104)

```c
  61 | ZTEST(fccu_scaling_tests, test_fc_temp_invalid_range_and_null_safety) {
  62 | int16_t temp_x100 = 1234;
  63 | 
  64 | /* Ochrona przed NULL */
  65 | zassert_false(calc_fc_temp_x100(1800, NULL));
  66 | 
  67 | /* Poza zakresem (0, 3070) mV -> zwraca false i nie nadpisuje wyjścia */
  68 | zassert_false(calc_fc_temp_x100(-10, &temp_x100));
  69 | zassert_false(calc_fc_temp_x100(0, &temp_x100));
  70 | zassert_false(calc_fc_temp_x100(10, &temp_x100)); /* v_sens <= 1.0 mV po podzieleniu przez 11 */
  71 | zassert_false(calc_fc_temp_x100(FCCU_FC_TEMP_ADC_MAX_MV, &temp_x100));
  72 | zassert_false(calc_fc_temp_x100(3300, &temp_x100));
  73 | zassert_equal(temp_x100, 1234);
  74 | }
  75 | 
  76 | ZTEST(fccu_scaling_tests, test_fc_temp_ntc_gain11_points_and_clamp) {
  77 | #if !FCCU_FC_TEMP_TYPE_PT1000
  78 | int16_t temp_x100 = 0;
  79 | 
  80 | /* Punkt tuż poniżej górnej granicy ADC (3069 mV) -> poprawny odczyt ~26.80 C */
  81 | zassert_true(calc_fc_temp_x100(FCCU_FC_TEMP_ADC_MAX_MV - 1, &temp_x100));
  82 | zassert_within(temp_x100, 2680, 15);
  83 | 
  84 | /* Punkty charakterystyczne NTC 1k (Beta=3950, R58=10k, Gain=11) */
  85 | zassert_true(calc_fc_temp_x100(2700, &temp_x100));
  86 | zassert_within(temp_x100, 3000, 15); /* ~30.00 C */
  87 | 
  88 | zassert_true(calc_fc_temp_x100(2217, &temp_x100));
  89 | zassert_within(temp_x100, 3500, 15); /* ~35.00 C */
  90 | 
  91 | zassert_true(calc_fc_temp_x100(1828, &temp_x100));
  92 | zassert_within(temp_x100, 4000, 15); /* ~40.00 C */
  93 | 
  94 | zassert_true(calc_fc_temp_x100(1257, &temp_x100));
  95 | zassert_within(temp_x100, 5000, 15); /* ~50.00 C */
  96 | 
  97 | zassert_true(calc_fc_temp_x100(455, &temp_x100));
  98 | zassert_within(temp_x100, 8000, 20); /* ~80.00 C */
  99 | 
 100 | /* Skrajnie niskie napięcie (zwarcie NTC) -> górny clamp 200.00 C */
 101 | zassert_true(calc_fc_temp_x100(12, &temp_x100));
 102 | zassert_equal(temp_x100, 20000);
 103 | #endif
 104 | }
```

**Co robi ten fragment jako całość:** Testuje matematykę termistora ogniwa i wykrywanie awarii czujnika.

- **Linie 61–74 (`test_fc_temp_invalid_range_and_null_safety`):** Potwierdza `false` i brak nadpisania zmiennej wyjściowej dla `NULL`, -10 mV, 0 mV, 10 mV (`v_sens`<=1 mV), 3070 mV i 3300 mV.
- **Linie 76–104 (`test_fc_temp_ntc_gain11_points_and_clamp`):** Sprawdza dokładność w punktach 3069 mV (~26,8°C), 2700 mV (~30°C), 2217 mV (~35°C), 1828 mV (~40°C), 1257 mV (~50°C), 455 mV (~80°C) oraz górny clamp 200,00°C przy 12 mV (zwarcie termistora).

---

### Plik `tests/src/test_fccu_events.c` — 6 testów kolejki 16 zdarzeń i atomowej siatki bezpieczeństwa (STOP / PURGE_DONE) (139 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_events.c`
>
> - **Po co ten plik istnieje:** Definiuje wspólne dla całego zestawu testów obiekty `fccu_event_q` i `fccu_crit_flags` oraz weryfikuje zachowanie funkcji `fccu_event_post()` w normalnej pracy i przy całkowitym przepełnieniu kolejki.
> - **Dlaczego napisano go właśnie tak:** Udowadnia, że nawet po zapchaniu wszystkich 16 miejsc w kolejce, komenda STOP (`u8_val` == 0) oraz `PURGE_TIMEOUT` zapalają niezależne bity atomowe, natomiast zwykłe zdarzenia (w tym START z `u8_val` == 1!) tych bitów nie ruszają.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Nie mielibyśmy dowodu, że zabezpieczenie przeciw przepełnieniu kolejki działa poprawnie.

#### `tests/src/test_fccu_events.c` (linie 1–65): Definicje kolejki/flag, funkcja pomocnicza fill_event_queue oraz testy 1–2 (NULL i FIFO)

**Kod źródłowy:** `tests/src/test_fccu_events.c` (linie 1–65)

```c
   1 | #include <errno.h>
   2 | #include <zephyr/ztest.h>
   3 | #include "fccu_events.h"
   4 | 
   5 | /* Wspólne definicje kolejki i flag krytycznych dla wszystkich testów ztest */
   6 | K_MSGQ_DEFINE(fccu_event_q, sizeof(fccu_event_t), 16, 4);
   7 | atomic_t fccu_crit_flags = ATOMIC_INIT(0);
   8 | 
   9 | static void fill_event_queue(void) {
  10 |     fccu_event_t filler = {
  11 |             .type         = FCCU_EVT_CAN_MAIN_VALVE,
  12 |             .timestamp_ms = 100U,
  13 |             .data.u8_val  = 1U
  14 |     };
  15 | 
  16 |     for (uint32_t i = 0U; i < 16U; i++) {
  17 |         filler.timestamp_ms = 100U + i;
  18 |         zassert_equal(fccu_event_post(&filler), 0);
  19 |     }
  20 |     zassert_equal(k_msgq_num_used_get(&fccu_event_q), 16U);
  21 |     zassert_equal(atomic_get(&fccu_crit_flags), 0);
  22 | }
  23 | 
  24 | static void before_each(void *f) {
  25 |     ARG_UNUSED(f);
  26 |     k_msgq_purge(&fccu_event_q);
  27 |     (void)atomic_set(&fccu_crit_flags, 0);
  28 | }
  29 | 
  30 | ZTEST_SUITE(fccu_events_tests, NULL, NULL, before_each, NULL, NULL);
  31 | 
  32 | ZTEST(fccu_events_tests, test_null_event_rejected) {
  33 | zassert_equal(fccu_event_post(NULL), -EINVAL);
  34 | zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);
  35 | zassert_equal(atomic_get(&fccu_crit_flags), 0);
  36 | }
  37 | 
  38 | ZTEST(fccu_events_tests, test_normal_post_fifo_and_no_crit_flags) {
  39 | fccu_event_t evt_stop = {
  40 |         .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
  41 |         .timestamp_ms = 1234U,
  42 |         .data.u8_val  = 0U
  43 | };
  44 | fccu_event_t evt_purge = {
  45 |         .type         = FCCU_EVT_PURGE_TIMEOUT,
  46 |         .timestamp_ms = 1334U
  47 | };
  48 | 
  49 | zassert_equal(fccu_event_post(&evt_stop), 0);
  50 | zassert_equal(fccu_event_post(&evt_purge), 0);
  51 | zassert_equal(k_msgq_num_used_get(&fccu_event_q), 2U);
  52 | zassert_equal(atomic_get(&fccu_crit_flags), 0);
  53 | 
  54 | fccu_event_t rx;
  55 | zassert_equal(k_msgq_get(&fccu_event_q, &rx, K_NO_WAIT), 0);
  56 | zassert_equal(rx.type, FCCU_EVT_CAN_SYSTEM_ENABLE);
  57 | zassert_equal(rx.timestamp_ms, 1234U);
  58 | zassert_equal(rx.data.u8_val, 0U);
  59 | 
  60 | zassert_equal(k_msgq_get(&fccu_event_q, &rx, K_NO_WAIT), 0);
  61 | zassert_equal(rx.type, FCCU_EVT_PURGE_TIMEOUT);
  62 | zassert_equal(rx.timestamp_ms, 1334U);
  63 | zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);
  64 | }
  65 | 
```

**Co robi ten fragment jako całość:** Tworzy środowisko kolejki i testuje poprawne kolejkowanie.

- **Linie 5–7 (`K_MSGQ_DEFINE` + `atomic_t` `fccu_crit_flags`):** Wspólne definicje używane również przez testy `fccu_can.c` (zastępują definicje z `main.c`).
- **Linie 9–28 (`fill_event_queue` + `before_each`):** Pomocnik zapełniający wszystkie 16 slotów kolejki oraz czyszczenie kolejki i flag przed każdym testem.
- **Linie 32–64 (`test_null_event_rejected`, `test_normal_post_fifo_and_no_crit_flags`):** Sprawdza `-EINVAL` dla `NULL` oraz poprawny odczyt FIFO dwóch zdarzeń przy zerowych flagach krytycznych.

#### `tests/src/test_fccu_events.c` (linie 66–139): Testy 3–6: przepełnienie kolejki dla STOP, PURGE_TIMEOUT, zwykłych zdarzeń i obu naraz

**Kod źródłowy:** `tests/src/test_fccu_events.c` (linie 66–139)

```c
  66 | ZTEST(fccu_events_tests, test_overflow_sets_stop_critical_flag) {
  67 | fill_event_queue();
  68 | 
  69 | fccu_event_t evt_stop = {
  70 |         .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
  71 |         .timestamp_ms = 5000U,
  72 |         .data.u8_val  = 0U
  73 | };
  74 | 
  75 | zassert_not_equal(fccu_event_post(&evt_stop), 0);
  76 | zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
  77 | zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
  78 | }
  79 | 
  80 | ZTEST(fccu_events_tests, test_overflow_sets_purge_done_critical_flag) {
  81 | fill_event_queue();
  82 | 
  83 | fccu_event_t evt_purge_done = {
  84 |         .type         = FCCU_EVT_PURGE_TIMEOUT,
  85 |         .timestamp_ms = 6000U
  86 | };
  87 | 
  88 | zassert_not_equal(fccu_event_post(&evt_purge_done), 0);
  89 | zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
  90 | zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
  91 | }
  92 | 
  93 | ZTEST(fccu_events_tests, test_overflow_non_critical_events_do_not_set_flags) {
  94 | fill_event_queue();
  95 | 
  96 | /* START (u8_val == 1U) przy przepełnieniu nie może ustawiać flagi STOP */
  97 | fccu_event_t evt_start = {
  98 |         .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
  99 |         .timestamp_ms = 7000U,
 100 |         .data.u8_val  = 1U
 101 | };
 102 | fccu_event_t evt_btn = {
 103 |         .type         = FCCU_EVT_BTN_SINGLE_CLICK,
 104 |         .timestamp_ms = 7001U
 105 | };
 106 | fccu_event_t evt_fan = {
 107 |         .type         = FCCU_EVT_CAN_FAN_CMD,
 108 |         .timestamp_ms = 7002U
 109 | };
 110 | 
 111 | zassert_not_equal(fccu_event_post(&evt_start), 0);
 112 | zassert_not_equal(fccu_event_post(&evt_btn), 0);
 113 | zassert_not_equal(fccu_event_post(&evt_fan), 0);
 114 | zassert_equal(atomic_get(&fccu_crit_flags), 0);
 115 | }
 116 | 
 117 | ZTEST(fccu_events_tests, test_overflow_both_critical_flags_independent) {
 118 | fill_event_queue();
 119 | 
 120 | fccu_event_t evt_stop = {
 121 |         .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
 122 |         .timestamp_ms = 8000U,
 123 |         .data.u8_val  = 0U
 124 | };
 125 | fccu_event_t evt_purge_done = {
 126 |         .type         = FCCU_EVT_PURGE_TIMEOUT,
 127 |         .timestamp_ms = 8001U
 128 | };
 129 | 
 130 | zassert_not_equal(fccu_event_post(&evt_stop), 0);
 131 | zassert_not_equal(fccu_event_post(&evt_purge_done), 0);
 132 | 
 133 | zassert_true(atomic_test_and_clear_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
 134 | zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
 135 | zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
 136 | 
 137 | zassert_true(atomic_test_and_clear_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
 138 | zassert_equal(atomic_get(&fccu_crit_flags), 0);
 139 | }
```

**Co robi ten fragment jako całość:** Testuje siatkę bezpieczeństwa w skrajnych warunkach przeciążenia.

- **Linie 66–91 (`test_overflow_sets_stop` / `purge_done_critical_flag`):** Po zapchaniu kolejki weryfikuje, że odrzucony STOP zapala wyłącznie bit 0, a odrzucony `PURGE_TIMEOUT` wyłącznie bit 1.
- **Linie 93–115 (`test_overflow_non_critical_events_do_not_set_flags`):** Sprawdza, że odrzucone START (`u8_val`==1), przycisk i komenda wentylatora zostawiają `fccu_crit_flags` == 0.
- **Linie 117–139 (`test_overflow_both_critical_flags_independent`):** Zapala oba bity naraz i potwierdza, że wyczyszczenie bitu STOP (`atomic_test_and_clear_bit`) nie kasuje bitu `PURGE_DONE`.

---

### Plik `tests/src/test_fccu_control_loop.c` — 7 testów integracyjnych całej pętli sterowania (z atrapą zegara, sprzętu i Flasha) (481 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_control_loop.c`
>
> - **Po co ten plik istnieje:** Testuje prawdziwy plik `src/core/fccu_controller.c` przez podstawienie deterministycznej atrapy `mock_hal`: sprawdza failsafe CAN 3000 ms, błąd zapisu Flash `-EIO` i odtworzenie ustawień po restarcie, flagi krytyczne STOP/`PURGE_DONE`, błąd NTC wymuszający 100% wentylatora w tym samym ticku, okresy 10/50/100/1000 ms, przycisk + auto-purge napięciowy oraz `NULL`.
> - **Dlaczego napisano go właśnie tak:** Dzięki wstrzyknięciu `mock_hal` zamiast prawdziwych pinów ESP32-S3 możemy przesuwać wirtualny zegar (1000 → 1010 → 1050 → 1100 → 2000 → 6900 ms) z dokładnością co do 1 milisekundy i w ułamku sekundy wykryć nawet subtelny błąd kolejności (taki jak kolejność ticku NTC 100 ms przed wentylatorem 50 ms!).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Nie mielibyśmy automatycznej weryfikacji współpracy wszystkich modułów (state + valves + fan + flow + scaling + Flash + CAN) w pętli głównej.

#### `tests/src/test_fccu_control_loop.c` (linie 1–49): Struktura atrapy mock_hal_state_t (rejestr wszystkich wywołań sprzętu)

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 1–49)

```c
   1 | #include <errno.h>
   2 | #include <string.h>
   3 | #include <zephyr/ztest.h>
   4 | 
   5 | #include "fccu_config.h"
   6 | #include "fccu_events.h"
   7 | #include "core/fccu_controller.h"
   8 | 
   9 | typedef struct {
  10 |     uint8_t  main_valve_state;
  11 |     uint8_t  purge_valve_state;
  12 |     uint8_t  fan_duty;
  13 |     uint16_t last_purge_schedule_ms;
  14 | 
  15 |     uint32_t set_main_calls;
  16 |     uint32_t set_purge_calls;
  17 |     uint32_t schedule_purge_calls;
  18 |     uint32_t set_fan_duty_calls;
  19 |     uint32_t emergency_stop_calls;
  20 | 
  21 |     uint32_t can_send_state_calls;
  22 |     uint8_t  last_tx_state;
  23 |     uint8_t  last_tx_main_valve;
  24 |     uint8_t  last_tx_purge_valve;
  25 |     uint8_t  last_tx_fan_state;
  26 |     uint8_t  last_tx_fan_duty;
  27 | 
  28 |     uint32_t         can_send_telemetry_calls;
  29 |     fccu_telemetry_t last_telemetry;
  30 | 
  31 |     bool    mcu_voltage_valid;
  32 |     int32_t mcu_voltage_mv;
  33 | 
  34 |     fccu_sensors_data_t  next_sensors;
  35 |     fccu_flow_snapshot_t next_flow;
  36 |     uint32_t             sensors_read_all_calls;
  37 |     uint32_t             sensors_read_temp_calls;
  38 |     uint32_t             sensors_read_slow_calls;
  39 |     uint32_t             sensors_get_flow_calls;
  40 | 
  41 |     bool                 storage_has_cfg;
  42 |     fccu_persisted_cfg_t stored_cfg;
  43 |     int                  storage_save_rc;
  44 |     uint32_t             storage_save_calls;
  45 | } mock_hal_state_t;
  46 | 
  47 | static mock_hal_state_t mock;
  48 | static fccu_controller_t ctrl;
  49 | 
```

**Co robi ten fragment jako całość:** Pamięta wszystko, co kontroler kazał zrobić fizycznemu sprzętowi: ostatni stan zaworów, moc PWM, ile razy zawołano `emergency_stop()`, co wysłano na CAN oraz co zapisano do wirtualnego Flasha.

- **Linie 9–46 (`mock_hal_state_t`):** Pola dla aktuatorów (stany i liczniki wywołań), wysłanych ramek `0x500` i ostatniej telemetrii, symulowanego napięcia MCU `0x104`, wstrzykiwanych odczytów czujników i przepływomierza oraz wirtualnej pamięci Flash z możliwością zasymulowania błędu (`storage_save_rc` = `-EIO`).
- **Linie 48–49 (`static` mock, ctrl):** Prywatna instancja atrapy i testowanego kontrolera.

#### `tests/src/test_fccu_control_loop.c` (linie 50–176): 14 funkcji atrapy (mock_*) oraz tablica mock_hal

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 50–176)

```c
  50 | static void mock_set_main_valve(uint8_t state) {
  51 |     mock.main_valve_state = state;
  52 |     mock.set_main_calls++;
  53 | }
  54 | 
  55 | static void mock_set_purge_valve(uint8_t state) {
  56 |     mock.purge_valve_state = state;
  57 |     mock.set_purge_calls++;
  58 | }
  59 | 
  60 | static void mock_schedule_purge_close(uint16_t duration_ms) {
  61 |     mock.last_purge_schedule_ms = duration_ms;
  62 |     mock.schedule_purge_calls++;
  63 | }
  64 | 
  65 | static void mock_set_fan_duty(uint8_t duty_percent) {
  66 |     mock.fan_duty = duty_percent;
  67 |     mock.set_fan_duty_calls++;
  68 | }
  69 | 
  70 | static void mock_emergency_stop(void) {
  71 |     mock.main_valve_state = 0U;
  72 |     mock.purge_valve_state = 0U;
  73 |     mock.fan_duty = 0U;
  74 |     mock.emergency_stop_calls++;
  75 | }
  76 | 
  77 | static void mock_can_send_state(uint8_t state, uint8_t main_valve, uint8_t purge_valve,
  78 |                                 uint8_t fan_state, uint8_t fan_duty) {
  79 |     mock.can_send_state_calls++;
  80 |     mock.last_tx_state       = state;
  81 |     mock.last_tx_main_valve  = main_valve;
  82 |     mock.last_tx_purge_valve = purge_valve;
  83 |     mock.last_tx_fan_state   = fan_state;
  84 |     mock.last_tx_fan_duty    = fan_duty;
  85 | }
  86 | 
  87 | static void mock_can_send_telemetry(const fccu_telemetry_t *tel) {
  88 |     mock.can_send_telemetry_calls++;
  89 |     if (tel != NULL) {
  90 |         mock.last_telemetry = *tel;
  91 |     }
  92 | }
  93 | 
  94 | static bool mock_can_get_mcu_fc_voltage_mv(int32_t *out_mv, uint32_t now_ms) {
  95 |     ARG_UNUSED(now_ms);
  96 |     if (!mock.mcu_voltage_valid || out_mv == NULL) {
  97 |         return false;
  98 |     }
  99 |     *out_mv = mock.mcu_voltage_mv;
 100 |     return true;
 101 | }
 102 | 
 103 | static void mock_sensors_read_all(fccu_sensors_data_t *out) {
 104 |     mock.sensors_read_all_calls++;
 105 |     if (out != NULL) {
 106 |         *out = mock.next_sensors;
 107 |     }
 108 | }
 109 | 
 110 | static void mock_sensors_read_temp(fccu_sensors_data_t *out) {
 111 |     mock.sensors_read_temp_calls++;
 112 |     if (out != NULL) {
 113 |         out->fc_temp_mv    = mock.next_sensors.fc_temp_mv;
 114 |         out->fc_temp_x100  = mock.next_sensors.fc_temp_x100;
 115 |         out->fc_temp_valid = mock.next_sensors.fc_temp_valid;
 116 |     }
 117 | }
 118 | 
 119 | static void mock_sensors_read_slow(fccu_sensors_data_t *out) {
 120 |     mock.sensors_read_slow_calls++;
 121 |     if (out != NULL) {
 122 |         out->lp_pressure_mv        = mock.next_sensors.lp_pressure_mv;
 123 |         out->hp_pressure_mv        = mock.next_sensors.hp_pressure_mv;
 124 |         out->fc_voltage_mv         = mock.next_sensors.fc_voltage_mv;
 125 |         out->sc_voltage_mv         = mock.next_sensors.sc_voltage_mv;
 126 |         out->fc_current_mv         = mock.next_sensors.fc_current_mv;
 127 |         out->ambient_temp_x100     = mock.next_sensors.ambient_temp_x100;
 128 |         out->ambient_humidity_x100 = mock.next_sensors.ambient_humidity_x100;
 129 |         out->ambient_pressure_x100 = mock.next_sensors.ambient_pressure_x100;
 130 |         out->ambient_valid         = mock.next_sensors.ambient_valid;
 131 |     }
 132 | }
 133 | 
 134 | static void mock_sensors_get_flow_snapshot(fccu_flow_snapshot_t *out) {
 135 |     mock.sensors_get_flow_calls++;
 136 |     if (out != NULL) {
 137 |         *out = mock.next_flow;
 138 |     }
 139 | }
 140 | 
 141 | static bool mock_storage_load(fccu_persisted_cfg_t *out) {
 142 |     if (!mock.storage_has_cfg || out == NULL) {
 143 |         return false;
 144 |     }
 145 |     *out = mock.stored_cfg;
 146 |     return true;
 147 | }
 148 | 
 149 | static int mock_storage_save(const fccu_persisted_cfg_t *cfg) {
 150 |     mock.storage_save_calls++;
 151 |     if (mock.storage_save_rc != 0) {
 152 |         return mock.storage_save_rc;
 153 |     }
 154 |     if (cfg != NULL) {
 155 |         mock.stored_cfg = *cfg;
 156 |         mock.storage_has_cfg = true;
 157 |     }
 158 |     return 0;
 159 | }
 160 | 
 161 | static const fccu_controller_hal_t mock_hal = {
 162 |         .set_main_valve            = mock_set_main_valve,
 163 |         .set_purge_valve           = mock_set_purge_valve,
 164 |         .schedule_purge_close      = mock_schedule_purge_close,
 165 |         .set_fan_duty              = mock_set_fan_duty,
 166 |         .emergency_stop            = mock_emergency_stop,
 167 |         .can_send_state            = mock_can_send_state,
 168 |         .can_send_telemetry        = mock_can_send_telemetry,
 169 |         .can_get_mcu_fc_voltage_mv = mock_can_get_mcu_fc_voltage_mv,
 170 |         .sensors_read_all          = mock_sensors_read_all,
 171 |         .sensors_read_temp         = mock_sensors_read_temp,
 172 |         .sensors_read_slow         = mock_sensors_read_slow,
 173 |         .sensors_get_flow_snapshot = mock_sensors_get_flow_snapshot,
 174 |         .storage_load              = mock_storage_load,
 175 |         .storage_save              = mock_storage_save
 176 | };
```

**Co robi ten fragment jako całość:** Zastępują prawdziwe sterowniki z `src/bsp`/ i `src/comm`/ lekkimi funkcjami zapisującymi każde wywołanie do struktury mock.

- **Linie 50–75 (atrapy aktuatorów):** `mock_set_main_valve`, `mock_set_purge_valve`, `mock_schedule_purge_close`, `mock_set_fan_duty`, `mock_emergency_stop` — zapisują stan i podbijają liczniki wywołań.
- **Linie 77–101 (atrapy CAN):** `mock_can_send_state`, `mock_can_send_telemetry`, `mock_can_get_mcu_fc_voltage_mv`.
- **Linie 103–139 (atrapy czujników i przepływomierza):** Podają kontrolerowi dokładnie takie napięcia, temperatury i impulsy, jakie ustawiliśmy w danym teście (`mock.next_sensors` / `mock.next_flow`).
- **Linie 141–159 (atrapy Flash NVS):** `mock_storage_load` i `mock_storage_save` — gdy ustawimy `mock.storage_save_rc` = `-EIO`, symuluje awarię pamięci Flash!
- **Linie 161–176 (`mock_hal`):** Tablica `fccu_controller_hal_t` wstrzykiwana do `fccu_controller_init(&ctrl, &mock_hal)`.

#### `tests/src/test_fccu_control_loop.c` (linie 177–202): Pomocnik ensure_running(), before_each() i rejestracja zestawu

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 177–202)

```c
 177 | 
 178 | static void ensure_running(uint32_t t_ms) {
 179 |     fccu_controller_start(&ctrl, t_ms);
 180 |     if (ctrl.state_ctx.state != STATE_RUNNING) {
 181 |         fccu_event_t evt = {
 182 |                 .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
 183 |                 .timestamp_ms = t_ms,
 184 |                 .data.u8_val  = 1U
 185 |         };
 186 |         fccu_controller_handle_event(&ctrl, &evt);
 187 |         fccu_controller_tick(&ctrl, t_ms);
 188 |     }
 189 |     zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);
 190 | }
 191 | 
 192 | static void before_each(void *f) {
 193 |     ARG_UNUSED(f);
 194 |     memset(&mock, 0, sizeof(mock));
 195 |     mock.next_sensors.fc_temp_valid = true;
 196 |     mock.next_sensors.fc_temp_x100  = 2800; /* 28.00 C */
 197 |     mock.next_sensors.ambient_valid = true;
 198 |     mock.next_sensors.ambient_temp_x100 = 2500;
 199 |     fccu_controller_init(&ctrl, &mock_hal);
 200 | }
 201 | 
 202 | ZTEST_SUITE(fccu_control_loop_tests, NULL, NULL, before_each, NULL, NULL);
```

**Co robi ten fragment jako całość:** Zapewnia czysty start i stan `STATE_RUNNING` przed scenariuszami roboczymi.

- **Linie 178–190 (`ensure_running`):** Uruchamia kontroler; jeśli auto-start jest wyłączony, wysyła dodatkowo zdarzenie CAN enable=1 i potwierdza wejście w `STATE_RUNNING`.
- **Linie 192–202 (`before_each` + `ZTEST_SUITE`):** Zeruje mock, ustawia ważną temperaturę pokojową 28,00°C (2800) i inicjalizuje kontroler.

#### `tests/src/test_fccu_control_loop.c` (linie 203–298): Testy 1 i 2: failsafe CAN 3000 ms oraz błąd Flash -EIO + pełny roundtrip

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 203–298)

```c
 203 | 
 204 | ZTEST(fccu_control_loop_tests, test_can_failsafe_3000ms_triggers_emergency_stop) {
 205 | #if FCCU_ENABLE_CAN_FAILSAFE
 206 | ensure_running(1000U);
 207 | 
 208 |     /* Otwórz zawór główny i ustaw wentylator na 60% */
 209 |     fccu_event_t evt_main = {
 210 |             .type         = FCCU_EVT_CAN_MAIN_VALVE,
 211 |             .timestamp_ms = 1000U,
 212 |             .data.u8_val  = 1U
 213 |     };
 214 |     fccu_event_t evt_fan = {
 215 |             .type             = FCCU_EVT_CAN_FAN_CMD,
 216 |             .timestamp_ms     = 1000U,
 217 |             .data.fan_cmd.on  = 1U,
 218 |             .data.fan_cmd.duty = 60U
 219 |     };
 220 |     fccu_controller_handle_event(&ctrl, &evt_main);
 221 |     fccu_controller_handle_event(&ctrl, &evt_fan);
 222 |     zassert_equal(mock.main_valve_state, 1U);
 223 |     zassert_equal(mock.fan_duty, 60U);
 224 | 
 225 |     /* Po 2999 ms bez ramki CAN -> system nadal pracuje */
 226 |     fccu_controller_tick(&ctrl, 1000U + FCCU_CAN_TIMEOUT_MS - 1U);
 227 |     zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);
 228 |     zassert_equal(mock.main_valve_state, 1U);
 229 |     zassert_equal(mock.emergency_stop_calls, 0U);
 230 | 
 231 |     /* Ramka podtrzymująca (np. enable=1) przesuwa timeout na 3900 + 3000 ms */
 232 |     fccu_event_t evt_keepalive = {
 233 |             .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
 234 |             .timestamp_ms = 3900U,
 235 |             .data.u8_val  = 1U
 236 |     };
 237 |     fccu_controller_handle_event(&ctrl, &evt_keepalive);
 238 |     fccu_controller_tick(&ctrl, 3900U + FCCU_CAN_TIMEOUT_MS - 1U);
 239 |     zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);
 240 | 
 241 |     /* Dokładnie po 3000 ms od ostatniej ramki -> STOPPED i emergency_stop() */
 242 |     fccu_controller_tick(&ctrl, 3900U + FCCU_CAN_TIMEOUT_MS);
 243 |     zassert_equal(ctrl.state_ctx.state, STATE_STOPPED);
 244 |     zassert_true(mock.emergency_stop_calls > 0U);
 245 |     zassert_equal(ctrl.valves_ctx.main_valve, 0U);
 246 |     zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
 247 |     zassert_equal(ctrl.fan_ctx.duty, 0U);
 248 |     zassert_equal(mock.main_valve_state, 0U);
 249 |     zassert_equal(mock.fan_duty, 0U);
 250 |     zassert_equal(mock.last_tx_state, (uint8_t)STATE_STOPPED);
 251 | #endif
 252 | }
 253 | 
 254 | ZTEST(fccu_control_loop_tests, test_storage_save_error_eio_and_success_roundtrip) {
 255 | /* Atrapa Flash zwraca błąd -EIO -> save_settings musi zwrócić -EIO */
 256 | mock.storage_save_rc = -EIO;
 257 | zassert_equal(fccu_controller_save_settings(&ctrl), -EIO);
 258 | zassert_equal(mock.storage_save_calls, 1U);
 259 | zassert_false(mock.storage_has_cfg);
 260 | 
 261 | /* Konfiguracja wentylatora i purge oraz poprawny zapis */
 262 | mock.storage_save_rc = 0;
 263 | fccu_fan_set_settings(&ctrl.fan_ctx, FAN_MODE_PID, 12U, 3U, 4U);
 264 | fccu_fan_set_manual_duty(&ctrl.fan_ctx, 1U, 75U);
 265 | zassert_true(fccu_valves_set_settings(&ctrl.valves_ctx, 25U, 180U, true,
 266 | PURGE_MODE_BOTH, 19200U, 7U));
 267 | 
 268 | zassert_equal(fccu_controller_save_settings(&ctrl), 0);
 269 | zassert_true(mock.storage_has_cfg);
 270 | zassert_equal(mock.stored_cfg.fan_mode, FAN_MODE_PID);
 271 | zassert_equal(mock.stored_cfg.fan_manual_on, 1U);
 272 | zassert_equal(mock.stored_cfg.fan_manual_duty, 75U);
 273 | zassert_equal(mock.stored_cfg.fan_p_gain, 12U);
 274 | zassert_equal(mock.stored_cfg.fan_i_gain, 3U);
 275 | zassert_equal(mock.stored_cfg.fan_d_gain, 4U);
 276 | zassert_equal(mock.stored_cfg.purge_mode, PURGE_MODE_BOTH);
 277 | zassert_equal(mock.stored_cfg.purge_interval_s, 25U);
 278 | zassert_equal(mock.stored_cfg.purge_duration_ms, 180U);
 279 | zassert_equal(mock.stored_cfg.purge_voltage_threshold_mv, 19200U);
 280 | zassert_equal(mock.stored_cfg.purge_voltage_cooldown_s, 7U);
 281 | 
 282 | /* Odtworzenie w świeżej instancji sterownika po restarcie */
 283 | fccu_controller_t restored;
 284 | fccu_controller_init(&restored, &mock_hal);
 285 | zassert_true(fccu_controller_load_settings(&restored));
 286 | zassert_equal(restored.fan_ctx.mode, FAN_MODE_PID);
 287 | zassert_equal(restored.fan_ctx.manual_state, 1U);
 288 | zassert_equal(restored.fan_ctx.manual_duty, 75U);
 289 | zassert_equal(restored.fan_ctx.p_gain, 12U);
 290 | zassert_equal(restored.fan_ctx.i_gain, 3U);
 291 | zassert_equal(restored.fan_ctx.d_gain, 4U);
 292 | zassert_equal(restored.valves_ctx.purge_mode, PURGE_MODE_BOTH);
 293 | zassert_equal(restored.valves_ctx.purge_interval_s, 25U);
 294 | zassert_equal(restored.valves_ctx.purge_duration_ms, 180U);
 295 | zassert_equal(restored.valves_ctx.purge_voltage_threshold_mv, 19200U);
 296 | zassert_equal(restored.valves_ctx.purge_voltage_cooldown_s, 7U);
 297 | }
 298 | 
```

**Co robi ten fragment jako całość:** Weryfikuje dwa kluczowe scenariusze niezawodności pętli głównej.

- **Linie 204–252 (`test_can_failsafe_3000ms_triggers_emergency_stop`):** Otwiera zawór główny i ustawia wentylator 60%. Sprawdza, że po 2999 ms wszystko nadal działa, ramka keepalive przesuwa limit na 3900 + 3000 ms, a dokładnie w 6900 ms system przechodzi w `STATE_STOPPED`, woła `emergency_stop()`, zamyka zawory, zeruje wentylator i nadaje `STATE_STOPPED` w `0x500`.
- **Linie 254–297 (`test_storage_save_error_eio_and_success_roundtrip`):** Ustawia błąd Flasha `-EIO` i potwierdza, że `fccu_controller_save_settings()` zwraca `-EIO`. Następnie przywraca rc=0, konfiguruje PID (12/3/4), moc ręczną 75% i purge BOTH (25 s / 180 ms / 19200 mV / 7 s), zapisuje, tworzy świeżą instancję 'restored' (jak po restarcie zasilania!) i potwierdza 100% odtworzenie wszystkich 11 pól.

#### `tests/src/test_fccu_control_loop.c` (linie 299–365): Testy 3 i 4: flagi krytyczne STOP/PURGE_DONE oraz awaria NTC -> 100% wentylatora

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 299–365)

```c
 299 | ZTEST(fccu_control_loop_tests, test_critical_flags_stop_and_purge_done) {
 300 | ensure_running(1000U);
 301 | 
 302 | /* Otwórz purge zdarzeniem ręcznym */
 303 | fccu_event_t evt_purge = {
 304 |         .type         = FCCU_EVT_CAN_MANUAL_PURGE,
 305 |         .timestamp_ms = 1100U
 306 | };
 307 | fccu_controller_handle_event(&ctrl, &evt_purge);
 308 | zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
 309 | zassert_equal(mock.purge_valve_state, 1U);
 310 | 
 311 | /* Symulacja utraconego zdarzenia PURGE_TIMEOUT przez flagę atomową */
 312 | atomic_t flags = ATOMIC_INIT(0);
 313 | atomic_set_bit(&flags, FCCU_CRIT_PURGE_DONE_BIT);
 314 | fccu_controller_process_crit_flags(&ctrl, &flags, 1200U);
 315 | 
 316 | zassert_equal(atomic_get(&flags), 0);
 317 | zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
 318 | zassert_equal(mock.purge_valve_state, 0U);
 319 | zassert_equal(mock.last_tx_purge_valve, 0U);
 320 | 
 321 | /* Symulacja utraconej komendy STOP przez flagę atomową */
 322 | atomic_set_bit(&flags, FCCU_CRIT_STOP_BIT);
 323 | fccu_controller_process_crit_flags(&ctrl, &flags, 1300U);
 324 | fccu_controller_tick(&ctrl, 1300U);
 325 | 
 326 | zassert_equal(atomic_get(&flags), 0);
 327 | zassert_equal(ctrl.state_ctx.state, STATE_STOPPED);
 328 | zassert_true(mock.emergency_stop_calls > 0U);
 329 | }
 330 | 
 331 | ZTEST(fccu_control_loop_tests, test_ntc_fault_forces_failsafe_100pct_fan_in_loop) {
 332 | ensure_running(1000U);
 333 | 
 334 | fccu_event_t evt_fan_cfg = {
 335 |         .type                     = FCCU_EVT_CAN_FAN_SETTINGS,
 336 |         .timestamp_ms             = 1010U,
 337 |         .data.fan_settings.mode   = FAN_MODE_LINEAR,
 338 |         .data.fan_settings.p_gain = 0U,
 339 |         .data.fan_settings.i_gain = 0U,
 340 |         .data.fan_settings.d_gain = 0U
 341 | };
 342 | fccu_controller_handle_event(&ctrl, &evt_fan_cfg);
 343 | zassert_equal(ctrl.fan_ctx.duty, 0U);
 344 | 
 345 | /* Uszkodzenie NTC w kroku 100 ms, a następnie reakcja regulatora w kroku 50 ms */
 346 | mock.next_sensors.fc_temp_valid = false;
 347 | mock.next_sensors.ambient_valid = false;
 348 | fccu_controller_tick(&ctrl, 1100U);
 349 | 
 350 | zassert_equal(ctrl.fan_ctx.state, 1U);
 351 | zassert_equal(ctrl.fan_ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
 352 | zassert_equal(mock.fan_duty, FCCU_FAN_DUTY_MAX_PCT);
 353 | 
 354 | /* Odzyskanie poprawnego pomiaru 28.00 C -> wyłączenie wentylatora */
 355 | mock.next_sensors.fc_temp_valid     = true;
 356 | mock.next_sensors.fc_temp_x100      = 2800;
 357 | mock.next_sensors.ambient_valid     = true;
 358 | mock.next_sensors.ambient_temp_x100 = 2800;
 359 | 
 360 | fccu_controller_tick(&ctrl, 1200U);
 361 | zassert_equal(ctrl.fan_ctx.state, 0U);
 362 | zassert_equal(ctrl.fan_ctx.duty, 0U);
 363 | zassert_equal(mock.fan_duty, 0U);
 364 | }
 365 | 
```

**Co robi ten fragment jako całość:** Sprawdza awaryjne ścieżki bezpieczeństwa w działającej pętli.

- **Linie 299–329 (`test_critical_flags_stop_and_purge_done`):** Otwiera purge, zapala bit `FCCU_CRIT_PURGE_DONE_BIT` i sprawdza natychmiastowe zamknięcie zaworu. Potem zapala `FCCU_CRIT_STOP_BIT` i sprawdza wejście w `STATE_STOPPED` + `emergency_stop()`.
- **Linie 331–364 (`test_ntc_fault_forces_failsafe_100pct_fan_in_loop`):** Ustawia tryb LINEAR, symuluje awarię czujnika NTC (`fc_temp_valid` = `false`) i w jednym ticku 1100 ms sprawdza natychmiastowe wymuszenie 100% mocy wentylatora (to ten test wykrył wcześniej opóźnienie kolejności 100 ms / 50 ms!). Po powrocie poprawnego 28°C wentylator gaśnie do 0%.

#### `tests/src/test_fccu_control_loop.c` (linie 366–481): Testy 5–7: dokładne okresy 10/50/100/1000 ms, przycisk + auto-purge napięciowy i NULL

**Kod źródłowy:** `tests/src/test_fccu_control_loop.c` (linie 366–481)

```c
 366 | ZTEST(fccu_control_loop_tests, test_periodic_loop_timings_10_50_100_1000ms) {
 367 | mock.next_sensors.lp_pressure_mv = 1500; /* 5.00 bar -> 500 */
 368 | mock.next_sensors.hp_pressure_mv = 1500; /* 175.00 bar -> 17500 */
 369 | mock.next_sensors.fc_voltage_mv  = 4300; /* 12.10 V -> 1210 */
 370 | mock.next_sensors.fc_current_mv  = 2100; /* +10.00 A -> 1000 */
 371 | mock.next_flow.effective_period_us = 10000U;
 372 | mock.next_flow.total_pulses        = 1000ULL;
 373 | 
 374 | ensure_running(1000U);
 375 | uint32_t base_state_tx = mock.can_send_state_calls;
 376 | uint32_t base_fan_tx   = mock.set_fan_duty_calls;
 377 | 
 378 | /* t = 1009 ms: żaden okres jeszcze nie minął */
 379 | fccu_controller_tick(&ctrl, 1009U);
 380 | zassert_equal(mock.can_send_state_calls, base_state_tx);
 381 | zassert_equal(mock.set_fan_duty_calls, base_fan_tx);
 382 | zassert_equal(mock.sensors_read_temp_calls, 0U);
 383 | zassert_equal(mock.can_send_telemetry_calls, 0U);
 384 | 
 385 | /* t = 1010 ms: wysyłka stanu 0x500 (10 ms) */
 386 | fccu_controller_tick(&ctrl, 1010U);
 387 | zassert_equal(mock.can_send_state_calls, base_state_tx + 1U);
 388 | zassert_equal(mock.set_fan_duty_calls, base_fan_tx);
 389 | 
 390 | /* t = 1050 ms: krok wentylatora (50 ms) */
 391 | fccu_controller_tick(&ctrl, 1050U);
 392 | zassert_equal(mock.set_fan_duty_calls, base_fan_tx + 1U);
 393 | zassert_equal(mock.sensors_read_temp_calls, 0U);
 394 | 
 395 | /* t = 1100 ms: pomiar temperatury NTC (100 ms) */
 396 | fccu_controller_tick(&ctrl, 1100U);
 397 | zassert_equal(mock.sensors_read_temp_calls, 1U);
 398 | zassert_equal(mock.can_send_telemetry_calls, 0U);
 399 | 
 400 | /* t = 2000 ms: wolne czujniki, przepływ i telemetria (1000 ms) */
 401 | fccu_controller_tick(&ctrl, 2000U);
 402 | zassert_equal(mock.sensors_read_slow_calls, 1U);
 403 | zassert_equal(mock.sensors_get_flow_calls, 1U);
 404 | zassert_equal(mock.can_send_telemetry_calls, 1U);
 405 | zassert_equal(mock.last_telemetry.total_volume_x1000, 1000U);
 406 | zassert_equal(mock.last_telemetry.lp_pressure_x100, 500U);
 407 | zassert_equal(mock.last_telemetry.hp_pressure_x100, 17500U);
 408 | zassert_equal(mock.last_telemetry.fc_voltage_x100, 1210);
 409 | zassert_equal(mock.last_telemetry.fc_current_x100, 1000);
 410 | }
 411 | 
 412 | ZTEST(fccu_control_loop_tests, test_button_and_auto_purge_voltage) {
 413 | ensure_running(1000U);
 414 | 
 415 | /* Single click otwiera zawór główny i synchronizuje timer purge */
 416 | fccu_event_t evt_single = {
 417 |         .type         = FCCU_EVT_BTN_SINGLE_CLICK,
 418 |         .timestamp_ms = 1100U
 419 | };
 420 | fccu_controller_handle_event(&ctrl, &evt_single);
 421 | zassert_equal(ctrl.valves_ctx.main_valve, 1U);
 422 | zassert_equal(mock.main_valve_state, 1U);
 423 | zassert_equal(ctrl.valves_ctx.last_purge_time_ms, 1100U);
 424 | 
 425 | /* Double click wyzwala purge i planuje jego zamknięcie */
 426 | fccu_event_t evt_double = {
 427 |         .type         = FCCU_EVT_BTN_DOUBLE_CLICK,
 428 |         .timestamp_ms = 1200U
 429 | };
 430 | fccu_controller_handle_event(&ctrl, &evt_double);
 431 | zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
 432 | zassert_equal(mock.purge_valve_state, 1U);
 433 | zassert_equal(mock.schedule_purge_calls, 1U);
 434 | zassert_equal(mock.last_purge_schedule_ms, FCCU_PURGE_DURATION_DEFAULT_MS);
 435 | 
 436 | /* Zdarzenie PURGE_TIMEOUT zamyka zawór */
 437 | fccu_event_t evt_timeout = {
 438 |         .type         = FCCU_EVT_PURGE_TIMEOUT,
 439 |         .timestamp_ms = 1300U
 440 | };
 441 | fccu_controller_handle_event(&ctrl, &evt_timeout);
 442 | zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
 443 | zassert_equal(mock.purge_valve_state, 0U);
 444 | 
 445 | /* Konfiguracja auto-purge napięciowego (próg 20000 mV, cooldown 1 s) */
 446 | fccu_event_t evt_vcfg = {
 447 |         .type                                     = FCCU_EVT_CAN_VALVE_SETTINGS,
 448 |         .timestamp_ms                             = 1400U,
 449 |         .data.valve_settings.interval_s           = 0U,
 450 |         .data.valve_settings.duration_ms          = 150U,
 451 |         .data.valve_settings.has_voltage_cfg      = 1U,
 452 |         .data.valve_settings.mode                 = PURGE_MODE_VOLTAGE,
 453 |         .data.valve_settings.voltage_threshold_mv = 20000U,
 454 |         .data.valve_settings.voltage_cooldown_s   = 1U
 455 | };
 456 | fccu_controller_handle_event(&ctrl, &evt_vcfg);
 457 | 
 458 | mock.mcu_voltage_valid = true;
 459 | mock.mcu_voltage_mv    = 19000;
 460 | 
 461 | /* Po 1000 ms od ostatniego purge (1200 -> 2200) -> automatyczne wyzwolenie */
 462 | fccu_controller_tick(&ctrl, 2200U);
 463 | zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
 464 | zassert_equal(mock.purge_valve_state, 1U);
 465 | zassert_equal(mock.last_purge_schedule_ms, 150U);
 466 | }
 467 | 
 468 | ZTEST(fccu_control_loop_tests, test_null_pointer_safety) {
 469 | atomic_t flags = ATOMIC_INIT(0);
 470 | fccu_event_t evt = { .type = FCCU_EVT_PURGE_TIMEOUT };
 471 | 
 472 | fccu_controller_init(NULL, &mock_hal);
 473 | zassert_false(fccu_controller_load_settings(NULL));
 474 | zassert_equal(fccu_controller_save_settings(NULL), -ENODEV);
 475 | fccu_controller_start(NULL, 0U);
 476 | fccu_controller_handle_event(NULL, &evt);
 477 | fccu_controller_handle_event(&ctrl, NULL);
 478 | fccu_controller_process_crit_flags(NULL, &flags, 0U);
 479 | fccu_controller_process_crit_flags(&ctrl, NULL, 0U);
 480 | fccu_controller_tick(NULL, 0U);
 481 | }
```

**Co robi ten fragment jako całość:** Weryfikuje harmonogram pętli, skalowanie telemetrii i obsługę zdarzeń fizycznych.

- **Linie 366–410 (`test_periodic_loop_timings_10_50_100_1000ms`):** Sprawdza po kolei: t=1009 ms (brak wywołań), 1010 ms (`0x500`), 1050 ms (wentylator), 1100 ms (NTC), 2000 ms (wolne czujniki + przepływ + telemetria ze zweryfikowanym skalowaniem LP=500, HP=17500, V=1210, I=1000, vol=1000).
- **Linie 412–466 (`test_button_and_auto_purge_voltage`):** Testuje single click (otwarcie `main_valve` + sync timera), double click (otwarcie purge + schedule), `PURGE_TIMEOUT` (zamknięcie) oraz automatyczne wyzwolenie purge przy V_FC = 19000 mV <= 20000 mV po 1 s cooldownu.
- **Linie 468–481 (`test_null_pointer_safety`):** Chroni wszystkie 7 funkcji kontrolera przed `NULL`.

---

### Plik `tests/src/test_fccu_can.c` — 7 testów warstwy CAN z atrapą sterownika Zephyra (DEVICE_API) (563 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `tests/src/test_fccu_can.c`
>
> - **Po co ten plik istnieje:** Testuje prawdziwy plik `src/comm/fccu_can.c` i bibliotekę `candef.h` bez fizycznej magistrali CAN: sprawdza 7 filtrów 29-bit, dokładne bajty ramek `0x500` / `0x502` / `0x504` / `0x506` (skala 0,001 → E8 03 00 00) / `0x507`, brak duplikatu `0x500` w telemetrii, obsługę `BUS_OFF` + `can_recover()`, dekodowanie wszystkich ramek RX wraz ze starymi 1B/4B oraz mnożenie x2 i timeout ramki MCU `0x104`.
> - **Dlaczego napisano go właśnie tak:** Używa makra Zephyra 4.x `DEVICE_API(can, mock_can_api)`, dzięki czemu nasza atrapa przechodzi wewnętrzne kontrole bezpieczeństwa jądra Zephyra (`DEVICE_API_IS(dev, can)`).
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Błąd w pakowaniu bajtów DBC (np. pomyłka skali 0,01 vs 0,001 w `0x506` albo brak × 2 w `0x104`) pozostałby ukryty aż do testów na pojeździe.

#### `tests/src/test_fccu_can.c` (linie 1–61): Struktury atrapy kontrolera CAN oraz atrapa diody system_status

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 1–61)

```c
   1 | #include <errno.h>
   2 | #include <string.h>
   3 | #include <zephyr/ztest.h>
   4 | #include <zephyr/device.h>
   5 | #include <zephyr/drivers/can.h>
   6 | 
   7 | #include "candef.h"
   8 | #include "fccu_config.h"
   9 | #include "fccu_events.h"
  10 | #include "bsp/system_status.h"
  11 | #include "comm/fccu_can.h"
  12 | 
  13 | #define MOCK_MAX_FILTERS 16U
  14 | #define MOCK_MAX_TX      16U
  15 | 
  16 | typedef struct {
  17 |     struct can_filter filter;
  18 |     can_rx_callback_t callback;
  19 |     void             *user_data;
  20 | } mock_rx_filter_t;
  21 | 
  22 | typedef struct {
  23 |     struct can_frame frame;
  24 |     k_timeout_t      timeout;
  25 |     bool             has_cb;
  26 | } mock_tx_record_t;
  27 | 
  28 | typedef struct {
  29 |     mock_rx_filter_t filters[MOCK_MAX_FILTERS];
  30 |     size_t           filter_count;
  31 | 
  32 |     mock_tx_record_t tx[MOCK_MAX_TX];
  33 |     size_t           tx_count;
  34 | 
  35 |     bool           started;
  36 |     enum can_state bus_state;
  37 |     uint32_t       recover_calls;
  38 | 
  39 |     int  add_filter_rc;
  40 |     int  start_rc;
  41 |     int  send_rc;
  42 |     int  send_cb_err;
  43 |     bool invoke_tx_cb;
  44 | } mock_can_state_t;
  45 | 
  46 | static mock_can_state_t mock_can;
  47 | static can_status       mock_sys_status = STATUS_CAN_ERROR;
  48 | 
  49 | /* Atrapa modułu system_status.c (bez GPIO i wątku LED) */
  50 | void init_system_status(void) {
  51 |     mock_sys_status = STATUS_CAN_ERROR;
  52 | }
  53 | 
  54 | void set_system_status(can_status new_status) {
  55 |     mock_sys_status = new_status;
  56 | }
  57 | 
  58 | can_status get_system_status(void) {
  59 |     return mock_sys_status;
  60 | }
  61 | 
```

**Co robi ten fragment jako całość:** Zapamiętuje wszystkie zarejestrowane filtry RX i wysłane ramki TX oraz zastępuje wątek diody LED prostą zmienną `mock_sys_status`.

- **Linie 12–47 (`mock_rx_filter_t`, `mock_tx_record_t`, `mock_can_state_t`):** Tablice na do 16 filtrów RX i 16 wysłanych ramek TX (wraz z ich timeoutem `K_NO_WAIT` / `K_MSEC(10)`), stan magistrali (ERROR_ACTIVE / `BUS_OFF` / STOPPED) i wstrzykiwane kody błędów.
- **Linie 50–60 (atrapa init/set/`get_system_status`):** Pozwala testom sprawdzić, czy `fccu_can.c` prawidłowo przełącza diodę między `STATUS_CAN_OK` a `STATUS_CAN_ERROR` bez uruchamiania GPIO.

#### `tests/src/test_fccu_can.c` (linie 62–167): Funkcje atrapy sterownika CAN, makro DEVICE_API(can, ...) i urządzenia ready/unready

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 62–167)

```c
  62 | static int mock_can_start(const struct device *dev) {
  63 |     ARG_UNUSED(dev);
  64 |     if (mock_can.start_rc != 0) {
  65 |         return mock_can.start_rc;
  66 |     }
  67 |     mock_can.started = true;
  68 |     return 0;
  69 | }
  70 | 
  71 | static int mock_can_add_rx_filter(const struct device *dev,
  72 |                                   can_rx_callback_t callback,
  73 |                                   void *user_data,
  74 |                                   const struct can_filter *filter) {
  75 |     ARG_UNUSED(dev);
  76 |     if (mock_can.add_filter_rc < 0) {
  77 |         return mock_can.add_filter_rc;
  78 |     }
  79 |     if (mock_can.filter_count >= MOCK_MAX_FILTERS) {
  80 |         return -ENOSPC;
  81 |     }
  82 | 
  83 |     size_t idx = mock_can.filter_count++;
  84 |     mock_can.filters[idx].filter    = *filter;
  85 |     mock_can.filters[idx].callback  = callback;
  86 |     mock_can.filters[idx].user_data = user_data;
  87 |     return (int)idx;
  88 | }
  89 | 
  90 | static int mock_can_send(const struct device *dev,
  91 |                          const struct can_frame *frame,
  92 |                          k_timeout_t timeout,
  93 |                          can_tx_callback_t callback,
  94 |                          void *user_data) {
  95 |     if (mock_can.tx_count < MOCK_MAX_TX) {
  96 |         mock_can.tx[mock_can.tx_count].frame   = *frame;
  97 |         mock_can.tx[mock_can.tx_count].timeout = timeout;
  98 |         mock_can.tx[mock_can.tx_count].has_cb  = (callback != NULL);
  99 |         mock_can.tx_count++;
 100 |     }
 101 | 
 102 |     if (mock_can.send_rc != 0) {
 103 |         return mock_can.send_rc;
 104 |     }
 105 | 
 106 |     if (callback != NULL && mock_can.invoke_tx_cb) {
 107 |         callback(dev, mock_can.send_cb_err, user_data);
 108 |     }
 109 | 
 110 |     return 0;
 111 | }
 112 | 
 113 | static int mock_can_get_state(const struct device *dev,
 114 |                               enum can_state *state,
 115 |                               struct can_bus_err_cnt *err_cnt) {
 116 |     ARG_UNUSED(dev);
 117 |     if (state != NULL) {
 118 |         *state = mock_can.bus_state;
 119 |     }
 120 |     if (err_cnt != NULL) {
 121 |         err_cnt->tx_err_cnt = 0U;
 122 |         err_cnt->rx_err_cnt = 0U;
 123 |     }
 124 |     return 0;
 125 | }
 126 | 
 127 | #ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
 128 | static int mock_can_recover(const struct device *dev, k_timeout_t timeout) {
 129 |     ARG_UNUSED(dev);
 130 |     ARG_UNUSED(timeout);
 131 |     mock_can.recover_calls++;
 132 |     return 0;
 133 | }
 134 | #endif
 135 | 
 136 | static DEVICE_API(can, mock_can_api) = {
 137 |         .start         = mock_can_start,
 138 |         .send          = mock_can_send,
 139 |         .add_rx_filter = mock_can_add_rx_filter,
 140 |         .get_state     = mock_can_get_state,
 141 | #ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
 142 |         .recover       = mock_can_recover,
 143 | #endif
 144 | };
 145 | 
 146 | static struct device_state mock_can_dev_state_ready = {
 147 |         .init_res    = 0,
 148 |         .initialized = true,
 149 | };
 150 | 
 151 | static struct device_state mock_can_dev_state_unready = {
 152 |         .init_res    = -ENODEV,
 153 |         .initialized = false,
 154 | };
 155 | 
 156 | static const struct device mock_can_dev = {
 157 |         .name  = "mock_can",
 158 |         .api   = &mock_can_api,
 159 |         .state = &mock_can_dev_state_ready,
 160 | };
 161 | 
 162 | static const struct device mock_can_dev_unready = {
 163 |         .name  = "mock_can_unready",
 164 |         .api   = &mock_can_api,
 165 |         .state = &mock_can_dev_state_unready,
 166 | };
 167 | 
```

**Co robi ten fragment jako całość:** Implementuje 5 metod sterownika CAN wymaganych przez Zephyra i tworzy dwa wirtualne urządzenia: sprawne (`mock_can_dev`) i niegotowe (`mock_can_dev_unready`).

- **Linie 62–134 (`mock_can_start`, `add_rx_filter`, send, `get_state`, recover):** Rejestrują filtry i ramki TX, wywołują callback `can_tx_cb` (symulując sprzętowe ACK) oraz zliczają wywołania `can_recover()`.
- **Linia 136 (`static` `DEVICE_API(can, mock_can_api)` = { ... }):** KLUCZOWE MAKRO ZEPHYRA 4.x! Umieszcza tablicę API w dedykowanej sekcji linkera sterowników CAN, bez czego `can_common.c` zgłasza asercję 'device API is not can'.
- **Linie 146–166 (`mock_can_dev` i `mock_can_dev_unready`):** Dwie instancje `struct` device do testowania zarówno normalnej pracy, jak i awarii niegotowego kontrolera (`-ENODEV`).

#### `tests/src/test_fccu_can.c` (linie 168–208): inject_rx_frame(), find_tx_by_id(), before_each() i rejestracja zestawu

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 168–208)

```c
 168 | static size_t inject_rx_frame(const struct can_frame *frame) {
 169 |     size_t matched = 0U;
 170 |     for (size_t i = 0U; i < mock_can.filter_count; i++) {
 171 |         const struct can_filter *f = &mock_can.filters[i].filter;
 172 |         bool filter_ide = (f->flags & CAN_FILTER_IDE) != 0U;
 173 |         bool frame_ide  = (frame->flags & CAN_FRAME_IDE) != 0U;
 174 | 
 175 |         if (filter_ide == frame_ide && ((frame->id & f->mask) == (f->id & f->mask))) {
 176 |             struct can_frame copy = *frame;
 177 |             mock_can.filters[i].callback(&mock_can_dev, &copy, mock_can.filters[i].user_data);
 178 |             matched++;
 179 |         }
 180 |     }
 181 |     return matched;
 182 | }
 183 | 
 184 | static const mock_tx_record_t *find_tx_by_id(uint32_t frame_id) {
 185 |     for (size_t i = 0U; i < mock_can.tx_count; i++) {
 186 |         if (mock_can.tx[i].frame.id == frame_id) {
 187 |             return &mock_can.tx[i];
 188 |         }
 189 |     }
 190 |     return NULL;
 191 | }
 192 | 
 193 | static void before_each(void *f) {
 194 |     ARG_UNUSED(f);
 195 |     memset(&mock_can, 0, sizeof(mock_can));
 196 |     mock_can.bus_state    = CAN_STATE_ERROR_ACTIVE;
 197 |     mock_can.invoke_tx_cb = true;
 198 | 
 199 |     mock_sys_status = STATUS_CAN_ERROR;
 200 |     k_msgq_purge(&fccu_event_q);
 201 |     (void)atomic_set(&fccu_crit_flags, 0);
 202 | 
 203 |     fccu_can_reset_for_test();
 204 |     fccu_can_set_device_for_test(&mock_can_dev);
 205 | }
 206 | 
 207 | ZTEST_SUITE(fccu_can_tests, NULL, NULL, before_each, NULL, NULL);
 208 | 
```

**Co robi ten fragment jako całość:** Narzędzia testowe symulujące fizyczne odebranie ramki przez filtry sprzętowe i wyszukiwanie wysłanych ramek po ID.

- **Linie 168–182 (`inject_rx_frame`):** Przechodzi przez wszystkie filtry założone przez `fccu_can_init()`, sprawdza zgodność flagi Extended ID (IDE) i maski 29-bit, po czym woła prawdziwy `can_rx_callback()` z `fccu_can.c`!
- **Linie 184–207 (`find_tx_by_id`, `before_each`, `ZTEST_SUITE`):** Czyści kolejkę zdarzeń, flagi krytyczne, stan wewnętrzny `fccu_can` (`fccu_can_reset_for_test`) i podpina sprawne `mock_can_dev`.

#### `tests/src/test_fccu_can.c` (linie 209–279): Testy 1 i 2: rejestracja 7 filtrów + obsługa błędów oraz wysyłka 0x500 i 0x507

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 209–279)

```c
 209 | ZTEST(fccu_can_tests, test_init_registers_filters_and_handles_errors) {
 210 | /* Nieprzygotowane urządzenie -> -ENODEV */
 211 | fccu_can_set_device_for_test(&mock_can_dev_unready);
 212 | zassert_equal(fccu_can_init(), -ENODEV);
 213 | 
 214 | /* Błąd dodania filtra RX */
 215 | fccu_can_set_device_for_test(&mock_can_dev);
 216 | mock_can.add_filter_rc = -ENOSPC;
 217 | zassert_equal(fccu_can_init(), -ENOSPC);
 218 | zassert_false(mock_can.started);
 219 | 
 220 | /* Błąd startu kontrolera CAN */
 221 | mock_can.add_filter_rc = 0;
 222 | mock_can.filter_count  = 0U;
 223 | mock_can.start_rc      = -EIO;
 224 | zassert_equal(fccu_can_init(), -EIO);
 225 | zassert_false(mock_can.started);
 226 | 
 227 | /* Poprawna inicjalizacja: 7 rozszerzonych filtrów 29-bit + start */
 228 | mock_can.start_rc     = 0;
 229 | mock_can.filter_count = 0U;
 230 | zassert_equal(fccu_can_init(), 0);
 231 | zassert_true(mock_can.started);
 232 | zassert_equal(mock_can.filter_count, 7U);
 233 | 
 234 | for (size_t i = 0U; i < mock_can.filter_count; i++) {
 235 | zassert_true((mock_can.filters[i].filter.flags & CAN_FILTER_IDE) != 0U);
 236 | zassert_equal(mock_can.filters[i].filter.mask, CAN_EXT_ID_MASK);
 237 | zassert_not_null(mock_can.filters[i].callback);
 238 | }
 239 | }
 240 | 
 241 | ZTEST(fccu_can_tests, test_send_state_0x500_and_flow_fast_0x507) {
 242 | fccu_can_send_state((uint8_t)STATE_RUNNING, 1U, 1U, 1U, 65U);
 243 | zassert_equal(mock_can.tx_count, 1U);
 244 | 
 245 | const mock_tx_record_t *st_rec = &mock_can.tx[0];
 246 | zassert_equal(st_rec->frame.id, CANDEF_FCCU_STATE_FRAME_ID);
 247 | zassert_equal(st_rec->frame.dlc, CANDEF_FCCU_STATE_LENGTH);
 248 | zassert_true((st_rec->frame.flags & CAN_FRAME_IDE) != 0U);
 249 | zassert_true(K_TIMEOUT_EQ(st_rec->timeout, K_NO_WAIT));
 250 | 
 251 | struct candef_fccu_state_t unpacked_state;
 252 | zassert_equal(candef_fccu_state_unpack(&unpacked_state, st_rec->frame.data, st_rec->frame.dlc), 0);
 253 | zassert_equal(unpacked_state.state, (uint8_t)STATE_RUNNING);
 254 | zassert_equal(unpacked_state.main_valve, 1U);
 255 | zassert_equal(unpacked_state.purge_valve, 1U);
 256 | zassert_equal(unpacked_state.fan_state, 1U);
 257 | zassert_equal(unpacked_state.fan_duty, 65U);
 258 | 
 259 | /* Ramka 0x507 (szybki przepływ 12.345 Ln/min -> 12345 = 0x00003039) */
 260 | fccu_can_send_flow_fast(12345U);
 261 | zassert_equal(mock_can.tx_count, 2U);
 262 | 
 263 | const mock_tx_record_t *fl_rec = &mock_can.tx[1];
 264 | zassert_equal(fl_rec->frame.id, CANDEF_FCCU_HYDROGEN_FLOW_FRAME_ID);
 265 | zassert_equal(fl_rec->frame.dlc, CANDEF_FCCU_HYDROGEN_FLOW_LENGTH);
 266 | zassert_true((fl_rec->frame.flags & CAN_FRAME_IDE) != 0U);
 267 | zassert_true(K_TIMEOUT_EQ(fl_rec->timeout, K_NO_WAIT));
 268 | zassert_equal(fl_rec->frame.data[0], 0x39U);
 269 | zassert_equal(fl_rec->frame.data[1], 0x30U);
 270 | zassert_equal(fl_rec->frame.data[2], 0x00U);
 271 | zassert_equal(fl_rec->frame.data[3], 0x00U);
 272 | 
 273 | /* Gdy urządzenie nie jest gotowe -> brak wysyłki */
 274 | fccu_can_set_device_for_test(&mock_can_dev_unready);
 275 | fccu_can_send_state((uint8_t)STATE_STOPPED, 0U, 0U, 0U, 0U);
 276 | fccu_can_send_flow_fast(999U);
 277 | zassert_equal(mock_can.tx_count, 2U);
 278 | }
 279 | 
```

**Co robi ten fragment jako całość:** Weryfikuje inicjalizację i szybkie ramki 100 Hz.

- **Linie 209–239 (`test_init_registers_filters_and_handles_errors`):** Sprawdza `-ENODEV` (unready), `-ENOSPC` (błąd filtra), `-EIO` (błąd startu) oraz poprawną rejestrację dokładnie 7 rozszerzonych filtrów 29-bit.
- **Linie 241–278 (`test_send_state_0x500_and_flow_fast_0x507`):** Weryfikuje nieblokującą wysyłkę (`K_NO_WAIT`) i pełne rozpakowanie `0x500` oraz dokładne bajty little-endian ramki `0x507` (12345 = 39 30 00 00) i brak wysyłki przy unready.

#### `tests/src/test_fccu_can.c` (linie 280–386): Testy 3 i 4: telemetria 0x506 (E8 03 00 00), brak duplikatu 0x500, ACK i BUS_OFF

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 280–386)

```c
 280 | ZTEST(fccu_can_tests, test_send_telemetry_0x506_scale_0001_and_no_dup_0x500) {
 281 | fccu_telemetry_t tel = {
 282 |         .state                 = STATE_RUNNING,
 283 |         .main_valve            = 1U,
 284 |         .purge_valve           = 0U,
 285 |         .fan_state             = 1U,
 286 |         .fan_duty              = 50U,
 287 |         .total_volume_x1000    = 1000U, /* 1.000 Ln -> 0x000003E8 -> E8 03 00 00 */
 288 |         .lp_pressure_x100      = 525U,
 289 |         .hp_pressure_x100      = 17500U,
 290 |         .fc_voltage_x100       = 2410,
 291 |         .fc_current_x100       = 1050,
 292 |         .fc_temp_x100          = 4125,
 293 |         .ambient_temp_x100     = 2350,
 294 |         .ambient_humidity_x100 = 4800U,
 295 |         .ambient_pressure_x100 = 1013U
 296 | };
 297 | 
 298 | /* Pierwsza wysyłka przed potwierdzeniem poprzedniego ACK -> ustawia ACK, status jeszcze ERROR */
 299 | fccu_can_send_telemetry(&tel);
 300 | zassert_equal(get_system_status(), STATUS_CAN_ERROR);
 301 | 
 302 | /* Brak duplikatu ramki 0x500 w fccu_can_send_telemetry() */
 303 | zassert_is_null(find_tx_by_id(CANDEF_FCCU_STATE_FRAME_ID));
 304 | 
 305 | /* Ramka 0x506: skala 0.001 Ln -> total_volume_x1000 = 1000 daje bajty E8 03 00 00 */
 306 | const mock_tx_record_t *h2_tot = find_tx_by_id(CANDEF_FCCU_HYDROGEN_TOTAL_FRAME_ID);
 307 | zassert_not_null(h2_tot);
 308 | zassert_equal(h2_tot->frame.dlc, 4U);
 309 | zassert_true((h2_tot->frame.flags & CAN_FRAME_IDE) != 0U);
 310 | zassert_equal(h2_tot->frame.data[0], 0xE8U);
 311 | zassert_equal(h2_tot->frame.data[1], 0x03U);
 312 | zassert_equal(h2_tot->frame.data[2], 0x00U);
 313 | zassert_equal(h2_tot->frame.data[3], 0x00U);
 314 | 
 315 | /* Ramka 0x502: LP i HP pressure */
 316 | const mock_tx_record_t *h2_p = find_tx_by_id(CANDEF_FCCU_HYDROGEN_FRAME_ID);
 317 | zassert_not_null(h2_p);
 318 | struct candef_fccu_hydrogen_t h2_unpacked;
 319 | zassert_equal(candef_fccu_hydrogen_unpack(&h2_unpacked, h2_p->frame.data, h2_p->frame.dlc), 0);
 320 | zassert_equal(h2_unpacked.h2_lp_pressure, 525U);
 321 | zassert_equal(h2_unpacked.h2_hp_pressure, 17500U);
 322 | zassert_equal(h2_unpacked.leakage_voltage, 0);
 323 | 
 324 | #if FCCU_USE_EXTRA_SENSORS
 325 | const mock_tx_record_t *pwr = find_tx_by_id(CANDEF_FCCU_POWER_FRAME_ID);
 326 |     zassert_not_null(pwr);
 327 |     struct candef_fccu_power_t pwr_unpacked;
 328 |     zassert_equal(candef_fccu_power_unpack(&pwr_unpacked, pwr->frame.data, pwr->frame.dlc), 0);
 329 |     zassert_equal(pwr_unpacked.fc_voltage, 2410);
 330 |     zassert_equal(pwr_unpacked.fc_current, 1050);
 331 | #endif
 332 | 
 333 | #if FCCU_USE_BME280 || FCCU_USE_FC_TEMP
 334 | const mock_tx_record_t *env = find_tx_by_id(CANDEF_FCCU_ENVIRONMENT_FRAME_ID);
 335 |     zassert_not_null(env);
 336 |     struct candef_fccu_environment_t env_unpacked;
 337 |     zassert_equal(candef_fccu_environment_unpack(&env_unpacked, env->frame.data, env->frame.dlc), 0);
 338 |     zassert_equal(env_unpacked.fc_temp_c, 4125);
 339 |     zassert_equal(env_unpacked.ambient_temp_c, 2350);
 340 |     zassert_equal(env_unpacked.ambient_humidity, 4800U);
 341 |     zassert_equal(env_unpacked.ambient_pressure, 1013U);
 342 | #endif
 343 | 
 344 | /* Druga wysyłka po otrzymanym ACK -> STATUS_CAN_OK */
 345 | mock_can.tx_count = 0U;
 346 | fccu_can_send_telemetry(&tel);
 347 | zassert_equal(get_system_status(), STATUS_CAN_OK);
 348 | 
 349 | /* Błąd TX -> STATUS_CAN_ERROR */
 350 | mock_can.send_rc = -EAGAIN;
 351 | fccu_can_send_telemetry(&tel);
 352 | zassert_equal(get_system_status(), STATUS_CAN_ERROR);
 353 | 
 354 | /* Ochrona przed NULL */
 355 | mock_can.tx_count = 0U;
 356 | fccu_can_send_telemetry(NULL);
 357 | zassert_equal(mock_can.tx_count, 0U);
 358 | }
 359 | 
 360 | ZTEST(fccu_can_tests, test_send_telemetry_bus_off_stopped_and_unready) {
 361 | fccu_telemetry_t tel = { .total_volume_x1000 = 100U };
 362 | 
 363 | /* BUS_OFF -> STATUS_CAN_ERROR + próba recovery, brak nadawania ramek */
 364 | set_system_status(STATUS_CAN_OK);
 365 | mock_can.bus_state = CAN_STATE_BUS_OFF;
 366 | fccu_can_send_telemetry(&tel);
 367 | zassert_equal(get_system_status(), STATUS_CAN_ERROR);
 368 | zassert_equal(mock_can.tx_count, 0U);
 369 | #ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
 370 | zassert_equal(mock_can.recover_calls, 1U);
 371 | #endif
 372 | 
 373 | /* CAN_STATE_STOPPED -> STATUS_CAN_ERROR, brak nadawania */
 374 | set_system_status(STATUS_CAN_OK);
 375 | mock_can.bus_state = CAN_STATE_STOPPED;
 376 | fccu_can_send_telemetry(&tel);
 377 | zassert_equal(get_system_status(), STATUS_CAN_ERROR);
 378 | zassert_equal(mock_can.tx_count, 0U);
 379 | 
 380 | /* Nieprzygotowane urządzenie -> STATUS_CAN_ERROR */
 381 | set_system_status(STATUS_CAN_OK);
 382 | fccu_can_set_device_for_test(&mock_can_dev_unready);
 383 | fccu_can_send_telemetry(&tel);
 384 | zassert_equal(get_system_status(), STATUS_CAN_ERROR);
 385 | }
 386 | 
```

**Co robi ten fragment jako całość:** Weryfikuje dokładną skalę 0,001 Ln, stany diody LED i podnoszenie po awarii `BUS_OFF`.

- **Linie 280–358 (`test_send_telemetry_0x506_scale_0001_and_no_dup_0x500`):** Potwierdza brak duplikatu `0x500`, dokładne 4 bajty ramki `0x506` dla 1000 (= E8 03 00 00), poprawne wartości w `0x502` i `0x504`, przejście diody na `STATUS_CAN_OK` w 2. cyklu po ACK, powrót na ERROR przy `-EAGAIN` oraz ochronę przed `NULL`.
- **Linie 360–385 (`test_send_telemetry_bus_off_stopped_and_unready`):** Sprawdza wywołanie `can_recover()` przy `BUS_OFF`, brak nadawania w STOPPED i status ERROR przy unready.

#### `tests/src/test_fccu_can.c` (linie 387–563): Testy 5–7: odbiór wszystkich ramek 0x510–0x521, kompatybilność wsteczna 1B/4B i MCU 0x104 x2

**Kod źródłowy:** `tests/src/test_fccu_can.c` (linie 387–563)

```c
 387 | ZTEST(fccu_can_tests, test_rx_command_frames_decoded_to_event_queue) {
 388 | zassert_equal(fccu_can_init(), 0);
 389 | 
 390 | struct can_frame rx;
 391 | fccu_event_t evt;
 392 | 
 393 | /* 1. 0x510 FCCU_SYSTEM_ENABLE = 1 */
 394 | memset(&rx, 0, sizeof(rx));
 395 | rx.id    = CANDEF_FCCU_SYSTEM_ENABLE_FRAME_ID;
 396 | rx.dlc   = CANDEF_FCCU_SYSTEM_ENABLE_LENGTH;
 397 | rx.flags = CAN_FRAME_IDE;
 398 | struct candef_fccu_system_enable_t en_msg = { .cmd_system_enable = 1U };
 399 | zassert_true(candef_fccu_system_enable_pack(rx.data, &en_msg, sizeof(rx.data)) > 0);
 400 | zassert_equal(inject_rx_frame(&rx), 1U);
 401 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 402 | zassert_equal(evt.type, FCCU_EVT_CAN_SYSTEM_ENABLE);
 403 | zassert_equal(evt.data.u8_val, 1U);
 404 | 
 405 | /* 2. 0x511 FCCU_MAIN_VALVE_COMMAND = 1 */
 406 | memset(&rx, 0, sizeof(rx));
 407 | rx.id    = CANDEF_FCCU_MAIN_VALVE_COMMAND_FRAME_ID;
 408 | rx.dlc   = CANDEF_FCCU_MAIN_VALVE_COMMAND_LENGTH;
 409 | rx.flags = CAN_FRAME_IDE;
 410 | struct candef_fccu_main_valve_command_t mv_msg = { .cmd_main_valve = 1U };
 411 | zassert_true(candef_fccu_main_valve_command_pack(rx.data, &mv_msg, sizeof(rx.data)) > 0);
 412 | zassert_equal(inject_rx_frame(&rx), 1U);
 413 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 414 | zassert_equal(evt.type, FCCU_EVT_CAN_MAIN_VALVE);
 415 | zassert_equal(evt.data.u8_val, 1U);
 416 | 
 417 | /* 3. 0x512 FCCU_MANUAL_PURGE: wartość 0 ignorowana, TRIGGER_PURGE trafia do kolejki */
 418 | memset(&rx, 0, sizeof(rx));
 419 | rx.id    = CANDEF_FCCU_MANUAL_PURGE_FRAME_ID;
 420 | rx.dlc   = CANDEF_FCCU_MANUAL_PURGE_LENGTH;
 421 | rx.flags = CAN_FRAME_IDE;
 422 | struct candef_fccu_manual_purge_t mp_msg = { .cmd_manual_purge = 0U };
 423 | zassert_true(candef_fccu_manual_purge_pack(rx.data, &mp_msg, sizeof(rx.data)) > 0);
 424 | zassert_equal(inject_rx_frame(&rx), 1U);
 425 | zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);
 426 | 
 427 | mp_msg.cmd_manual_purge = CANDEF_FCCU_MANUAL_PURGE_CMD_MANUAL_PURGE_TRIGGER_PURGE_CHOICE;
 428 | zassert_true(candef_fccu_manual_purge_pack(rx.data, &mp_msg, sizeof(rx.data)) > 0);
 429 | zassert_equal(inject_rx_frame(&rx), 1U);
 430 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 431 | zassert_equal(evt.type, FCCU_EVT_CAN_MANUAL_PURGE);
 432 | 
 433 | /* 4. 0x513 FCCU_FAN (2 bajty) */
 434 | memset(&rx, 0, sizeof(rx));
 435 | rx.id    = CANDEF_FCCU_FAN_FRAME_ID;
 436 | rx.dlc   = CANDEF_FCCU_FAN_LENGTH;
 437 | rx.flags = CAN_FRAME_IDE;
 438 | struct candef_fccu_fan_t fan_msg = { .cmd_fan_on = 1U, .cmd_fan_duty = 73U };
 439 | zassert_true(candef_fccu_fan_pack(rx.data, &fan_msg, sizeof(rx.data)) > 0);
 440 | zassert_equal(inject_rx_frame(&rx), 1U);
 441 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 442 | zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
 443 | zassert_equal(evt.data.fan_cmd.on, 1U);
 444 | zassert_equal(evt.data.fan_cmd.duty, 73U);
 445 | 
 446 | /* 5. 0x520 FCCU_FAN_SETTINGS */
 447 | memset(&rx, 0, sizeof(rx));
 448 | rx.id    = CANDEF_FCCU_FAN_SETTINGS_FRAME_ID;
 449 | rx.dlc   = CANDEF_FCCU_FAN_SETTINGS_LENGTH;
 450 | rx.flags = CAN_FRAME_IDE;
 451 | struct candef_fccu_fan_settings_t fcfg = {
 452 |         .fan_mode = 2U,
 453 |         .p_gain   = 15U,
 454 |         .i_gain   = 4U,
 455 |         .d_gain   = 7U
 456 | };
 457 | zassert_true(candef_fccu_fan_settings_pack(rx.data, &fcfg, sizeof(rx.data)) > 0);
 458 | zassert_equal(inject_rx_frame(&rx), 1U);
 459 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 460 | zassert_equal(evt.type, FCCU_EVT_CAN_FAN_SETTINGS);
 461 | zassert_equal(evt.data.fan_settings.mode, 2U);
 462 | zassert_equal(evt.data.fan_settings.p_gain, 15U);
 463 | zassert_equal(evt.data.fan_settings.i_gain, 4U);
 464 | zassert_equal(evt.data.fan_settings.d_gain, 7U);
 465 | 
 466 | /* 6. 0x521 FCCU_VALVE_SETTINGS (8 bajtów; ujemny interwał -> 0) */
 467 | memset(&rx, 0, sizeof(rx));
 468 | rx.id    = CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID;
 469 | rx.dlc   = CANDEF_FCCU_VALVE_SETTINGS_LENGTH;
 470 | rx.flags = CAN_FRAME_IDE;
 471 | struct candef_fccu_valve_settings_t vcfg = {
 472 |         .purge_interval_s           = -1,
 473 |         .purge_duration_ms          = 220U,
 474 |         .purge_mode                 = 2U,
 475 |         .purge_voltage_threshold_mv = 19500U,
 476 |         .purge_voltage_cooldown_s   = 6U
 477 | };
 478 | zassert_true(candef_fccu_valve_settings_pack(rx.data, &vcfg, sizeof(rx.data)) > 0);
 479 | zassert_equal(inject_rx_frame(&rx), 1U);
 480 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 481 | zassert_equal(evt.type, FCCU_EVT_CAN_VALVE_SETTINGS);
 482 | zassert_equal(evt.data.valve_settings.interval_s, 0U);
 483 | zassert_equal(evt.data.valve_settings.duration_ms, 220U);
 484 | zassert_equal(evt.data.valve_settings.has_voltage_cfg, 1U);
 485 | zassert_equal(evt.data.valve_settings.mode, 2U);
 486 | zassert_equal(evt.data.valve_settings.voltage_threshold_mv, 19500U);
 487 | zassert_equal(evt.data.valve_settings.voltage_cooldown_s, 6U);
 488 | }
 489 | 
 490 | ZTEST(fccu_can_tests, test_rx_legacy_frames_0x513_and_0x521) {
 491 | zassert_equal(fccu_can_init(), 0);
 492 | 
 493 | struct can_frame rx;
 494 | fccu_event_t evt;
 495 | 
 496 | /* Stara 1-bajtowa ramka 0x513 ON -> duty=100% */
 497 | memset(&rx, 0, sizeof(rx));
 498 | rx.id      = CANDEF_FCCU_FAN_FRAME_ID;
 499 | rx.dlc     = 1U;
 500 | rx.flags   = CAN_FRAME_IDE;
 501 | rx.data[0] = 1U;
 502 | zassert_equal(inject_rx_frame(&rx), 1U);
 503 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 504 | zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
 505 | zassert_equal(evt.data.fan_cmd.on, 1U);
 506 | zassert_equal(evt.data.fan_cmd.duty, FCCU_FAN_DUTY_MAX_PCT);
 507 | 
 508 | /* Stara 1-bajtowa ramka 0x513 OFF -> duty=0% */
 509 | rx.data[0] = 0U;
 510 | zassert_equal(inject_rx_frame(&rx), 1U);
 511 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 512 | zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
 513 | zassert_equal(evt.data.fan_cmd.on, 0U);
 514 | zassert_equal(evt.data.fan_cmd.duty, FCCU_FAN_DUTY_MIN_PCT);
 515 | 
 516 | /* Stara 4-bajtowa ramka 0x521 (interval=30 s, duration=150 ms, has_voltage_cfg=0) */
 517 | memset(&rx, 0, sizeof(rx));
 518 | rx.id      = CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID;
 519 | rx.dlc     = 4U;
 520 | rx.flags   = CAN_FRAME_IDE;
 521 | rx.data[0] = 30U;
 522 | rx.data[1] = 0U;
 523 | rx.data[2] = 150U;
 524 | rx.data[3] = 0U;
 525 | zassert_equal(inject_rx_frame(&rx), 1U);
 526 | zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
 527 | zassert_equal(evt.type, FCCU_EVT_CAN_VALVE_SETTINGS);
 528 | zassert_equal(evt.data.valve_settings.interval_s, 30U);
 529 | zassert_equal(evt.data.valve_settings.duration_ms, 150U);
 530 | zassert_equal(evt.data.valve_settings.has_voltage_cfg, 0U);
 531 | }
 532 | 
 533 | ZTEST(fccu_can_tests, test_rx_mcu_voltage_0x104_scale_x2_and_timeout) {
 534 | zassert_equal(fccu_can_init(), 0);
 535 | 
 536 | int32_t mv = 0;
 537 | 
 538 | /* Przed pierwszą ramką 0x104 i dla NULL -> false */
 539 | zassert_false(fccu_can_get_mcu_fc_voltage_mv(NULL, 1000U));
 540 | zassert_false(fccu_can_get_mcu_fc_voltage_mv(&mv, 1000U));
 541 | 
 542 | /* Ramka 0x104: raw = 10225 (skala 0.002 V) -> 20450 mV */
 543 | struct can_frame rx;
 544 | memset(&rx, 0, sizeof(rx));
 545 | rx.id    = CANDEF_MCU_ANALOG_FUEL_CELL_FRAME_ID;
 546 | rx.dlc   = CANDEF_MCU_ANALOG_FUEL_CELL_LENGTH;
 547 | rx.flags = CAN_FRAME_IDE;
 548 | struct candef_mcu_analog_fuel_cell_t mcu_msg = {
 549 |         .fuel_cell_output_voltage = 10225
 550 | };
 551 | zassert_true(candef_mcu_analog_fuel_cell_pack(rx.data, &mcu_msg, sizeof(rx.data)) > 0);
 552 | 
 553 | uint32_t t_before = k_uptime_get_32();
 554 | zassert_equal(inject_rx_frame(&rx), 1U);
 555 | uint32_t t_after = k_uptime_get_32();
 556 | 
 557 | /* Pomiar ważny w oknie FCCU_MCU_VOLTAGE_TIMEOUT_MS */
 558 | zassert_true(fccu_can_get_mcu_fc_voltage_mv(&mv, t_before + FCCU_MCU_VOLTAGE_TIMEOUT_MS));
 559 | zassert_equal(mv, 20450);
 560 | 
 561 | /* Po przekroczeniu timeoutu -> false */
 562 | zassert_false(fccu_can_get_mcu_fc_voltage_mv(&mv, t_after + FCCU_MCU_VOLTAGE_TIMEOUT_MS + 1U));
 563 | }
```

**Co robi ten fragment jako całość:** Weryfikuje całą ścieżkę odbiorczą CAN od surowych bajtów aż do zdarzeń w `fccu_event_q`.

- **Linie 387–488 (`test_rx_command_frames_decoded_to_event_queue`):** Wstrzykuje po kolei wszystkie 6 ramek komend (`0x510`, `0x511`, `0x512` z ignorowaniem 0 i akceptacją `TRIGGER_PURGE`, `0x513` 2B, `0x520` PID, `0x521` 8B z ujemnym interwałem -1 → `0U`) i sprawdza każde wyjęte zdarzenie.
- **Linie 490–531 (`test_rx_legacy_frames_0x513_and_0x521`):** Potwierdza obsługę starej 1-bajtowej ramki `0x513` (`ON->100`%, `OFF->0`%) i starej 4-bajtowej ramki `0x521` (`has_voltage_cfg` == `0U`).
- **Linie 533–563 (`test_rx_mcu_voltage_0x104_scale_x2_and_timeout`):** Wstrzykuje surową wartość 10225 w ramce `0x104` i potwierdza przeliczenie x2 → 20450 mV, ważność w oknie 2000 ms oraz zwrócenie `false` po 2001 ms (i dla `NULL`).

---

## Część IX. Stanowiskowy tester CAN na komputer PC — fccu_tester.py (903 linie — blok po bloku)

Plik `fccu_tester.py` to kompletna aplikacja okienkowa w języku Python (biblioteki tkinter + python-can), która zamienia laptop z przejściówką PCAN-USB w profesjonalne stanowisko diagnostyczne dla płytki FCCU v2. Nie wymaga ładowania pliku `.dbc` — ma zakodowany 1:1 dokładnie taki sam układ bajtów, jaki generuje `lib-can-definitions`. Pozwala ręcznie klikać wszystkie komendy, symulować napięcie ogniwa z MCU (ramka `0x104`), oglądać telemetrię na żywo oraz uruchomić 7 automatycznych testów odbiorczych PASS/FAIL.

---

### Plik `fccu_tester.py` — Kompletna aplikacja diagnostyczna PC (GUI + wątki CAN + automatyczne testy 1–7) (903 linii)

> [!NOTE]
> **Karta informacyjna pliku:** `fccu_tester.py`
>
> - **Po co ten plik istnieje:** Służy do testowania prawdziwej płytki FCCU v2 na biurku (przez adapter PCAN_USBBUS1 @ 500 kbps) zarówno przed montażem w bolidzie, jak i po każdej zmianie w firmware.
> - **Dlaczego napisano go właśnie tak:** Używa wielowątkowości (osobny wątek odbioru RX, osobny wątek cyklicznego symulatora MCU `0x104`, osobny wątek automatycznych testów oraz główny wątek GUI tkinter odświeżany co 100 ms), chroniąc współdzielony słownik telemetry zamkiem `threading.Lock`(), żeby okno nigdy się nie zawieszało.
> - **Co się stanie, jeśli go usuniesz lub zepsujesz:** Sam sterownik na płytce nadal będzie działać, ale stracisz gotowe narzędzie graficzne do szybkiego sprawdzania wszystkich funkcji FCCU na biurku.

#### `fccu_tester.py` (linie 1–50): Nagłówek, importy i stałe słowniki (stany, tryby, ID ramek i lista 7 testów)

**Kod źródłowy:** `fccu_tester.py` (linie 1–50)

```python
   1 | #!/usr/bin/env python3
   2 | """
   3 | FCCU v2 — Ostateczny tester CAN (ręczny + automatyczne testy PASS/FAIL)
   4 | Interfejs domyślny: PCAN_USBBUS1 @ 500 kbps (Extended CAN IDs).
   5 | Nie wymaga ładowania pliku .dbc — układ bajtów zgodny 1:1 z hydrogreen-can-definitions.dbc.
   6 | """
   7 | 
   8 | import queue
   9 | import struct
  10 | import threading
  11 | import time
  12 | from collections import deque
  13 | import tkinter as tk
  14 | from tkinter import messagebox, ttk
  15 | 
  16 | import can
  17 | 
  18 | 
  19 | STATE_LABELS = {
  20 |     0: "INIT (0)",
  21 |     1: "STARTING (1)",
  22 |     2: "RUNNING (2)",
  23 |     3: "STOPPED (3)",
  24 | }
  25 | 
  26 | FAN_MODE_MAP = {
  27 |     "0 - MANUAL": 0,
  28 |     "1 - LINEAR": 1,
  29 |     "2 - PID": 2,
  30 | }
  31 | 
  32 | PURGE_MODE_MAP = {
  33 |     "0 - TIME": 0,
  34 |     "1 - VOLTAGE": 1,
  35 |     "2 - BOTH": 2,
  36 | }
  37 | 
  38 | FCCU_RX_IDS = {0x500, 0x501, 0x502, 0x503, 0x504, 0x505, 0x506, 0x507}
  39 | 
  40 | TEST_SPECS = [
  41 |     ("t1_boot",  "1. Auto-start INIT -> RUNNING (0x500)"),
  42 |     ("t2_flow",  "2. Przepływ 0x506 (1 Hz) + 0x507 (100 Hz)"),
  43 |     ("t3_temp",  "3. Termistor FC / środowisko (0x504)"),
  44 |     ("t4_fan",   "4. Wentylator 30% + STOPPED -> RUNNING"),
  45 |     ("t5_lock",  "5. Blokada auto-purge (MAIN_VALVE=0)"),
  46 |     ("t6_purge", "6. Auto-purge (MAIN_VALVE=1: V_FC + TIME)"),
  47 |     ("t7_flash", "7. Pamięć Flash po restarcie zasilania"),
  48 | ]
  49 | 
  50 | 
```

**Co robi ten fragment jako całość:** Ładuje biblioteki Pythona i definiuje czytelne nazwy dla liczb z ramek CAN oraz etykiety 7 testów automatycznych.

- **Linie 1–16 (docstring i importy):** queue (bezpieczna kolejka logów do okna), `struct` (pakowanie/rozpakowywanie bajtów little-endian jak w C!), threading (wątki i zamki), time, deque (szybka kolejka znaczników czasu do liczenia Hz ramki `0x507`), tkinter/ttk (okno aplikacji), can (biblioteka python-can do obsługi PCAN-USB).
- **Linie 19–38 (`STATE_LABELS`, `FAN_MODE_MAP`, `PURGE_MODE_MAP`, `FCCU_RX_IDS`):** Słowniki tłumaczące kody 0..3 na napisy oraz zbiór 8 identyfikatorów CAN nadawanych przez FCCU (`0x500`–`0x507`).
- **Linie 40–48 (`TEST_SPECS`):** Lista 7 automatycznych procedur weryfikacyjnych wyświetlanych w panelu PASS/FAIL.

#### `fccu_tester.py` (linie 51–112): Konstruktor FCCUTesterApp.__init__() — inicjalizacja stanu i słownika telemetrii

**Kod źródłowy:** `fccu_tester.py` (linie 51–112)

```python
  51 | class FCCUTesterApp:
  52 |     def __init__(self, root: tk.Tk) -> None:
  53 |         self.root = root
  54 |         self.root.title("FCCU v2 — Ostateczny Tester CAN")
  55 |         self.root.geometry("1320x880")
  56 | 
  57 |         self.bus = None
  58 |         self.running = False
  59 |         self.rx_thread = None
  60 |         self.mcu_tx_thread = None
  61 | 
  62 |         self.auto_test_thread = None
  63 |         self.auto_test_stop = threading.Event()
  64 |         self.auto_test_running = False
  65 | 
  66 |         self.lock = threading.Lock()
  67 |         self.log_queue: queue.Queue[str] = queue.Queue(maxsize=1500)
  68 | 
  69 |         self.telemetry = {
  70 |             "state": None,
  71 |             "main_valve": None,
  72 |             "purge_valve": None,
  73 |             "fan_state": None,
  74 |             "fan_duty": None,
  75 |             "h2_lp": 0.0,
  76 |             "h2_hp": 0.0,
  77 |             "leakage_v": 0.0,
  78 |             "h2_total": 0.0,
  79 |             "h2_flow": 0.0,
  80 |             "fc_temp_c": 0.0,
  81 |             "amb_temp_c": 0.0,
  82 |             "amb_hum": 0.0,
  83 |             "amb_press": 0.0,
  84 |             "fc_v": 0.0,
  85 |             "fc_a": 0.0,
  86 |             "dcdc_v": 0.0,
  87 |             "dcdc_a": 0.0,
  88 |             "last_rx_500": None,
  89 |             "last_rx_504": None,
  90 |             "last_rx_506": None,
  91 |             "last_rx_507": None,
  92 |             "count_504": 0,
  93 |             "count_506": 0,
  94 |             "count_507": 0,
  95 |             "purge_count": 0,
  96 |             "last_purge_ts": None,
  97 |             "prev_purge_valve": 0,
  98 |         }
  99 |         self.rx_507_times: deque[float] = deque(maxlen=2500)
 100 | 
 101 |         self.test_status: dict[str, tuple[str, str]] = {
 102 |             key: ("OCZEKUJE", "#555555") for key, _ in TEST_SPECS
 103 |         }
 104 |         self.auto_progress_text = "Gotowy do testów"
 105 | 
 106 |         self._build_ui()
 107 |         self.root.protocol("WM_DELETE_WINDOW", self._on_close)
 108 |         self.root.after(100, self._refresh_ui)
 109 | 
 110 |     # ------------------------------------------------------------------
 111 |     # GUI
 112 |     # ------------------------------------------------------------------
```

**Co robi ten fragment jako całość:** Tworzy główne okno 1320x880, inicjalizuje zmienne wątków, kolejkę logów (maks. 1500 linii) oraz słownik `self.telemetry` trzymający ostatnie odebrane wartości.

- **Linie 52–67 (okno, bus, wątki, Lock, `log_queue`):** Tworzy `self.lock` (chroni dostęp do danych z kilku wątków naraz), `self.auto_test_stop` (zdarzenie do bezpiecznego przerywania testów przyciskiem 'Przerwij') i kolejkę logów.
- **Linie 69–105 (`self.telemetry`, `rx_507_times`, `test_status`):** Przechowuje wszystkie odczyty z ramek `0x500`–`0x507`, licznik narastających zboczy przedmuchu (`purge_count`), bufor ostatnich 2500 znaczników czasu ramki `0x507` (do pomiaru częstotliwości w Hz) oraz statusy 7 testów ('OCZEKUJE').
- **Linie 106–108 (`_build_ui`, `WM_DELETE_WINDOW`, `_refresh_ui`):** Buduje interfejs, podpina bezpieczne rozłączanie CAN przy zamykaniu okna i uruchamia pętlę odświeżania ekranu co 100 ms (10 Hz).

#### `fccu_tester.py` (linie 113–170): Główny układ okna _build_ui() — pasek połączenia CAN i dolny dziennik logów

**Kod źródłowy:** `fccu_tester.py` (linie 113–170)

```python
 113 |     def _build_ui(self) -> None:
 114 |         top = ttk.LabelFrame(self.root, text="Połączenie CAN (Extended IDs, 500 kbps)", padding=6)
 115 |         top.pack(fill="x", padx=8, pady=4)
 116 | 
 117 |         ttk.Label(top, text="Interfejs:").grid(row=0, column=0, sticky="w")
 118 |         self.iface_var = tk.StringVar(value="pcan")
 119 |         ttk.Entry(top, textvariable=self.iface_var, width=10).grid(row=0, column=1, padx=4)
 120 | 
 121 |         ttk.Label(top, text="Kanał:").grid(row=0, column=2, sticky="w")
 122 |         self.channel_var = tk.StringVar(value="PCAN_USBBUS1")
 123 |         ttk.Entry(top, textvariable=self.channel_var, width=16).grid(row=0, column=3, padx=4)
 124 | 
 125 |         ttk.Label(top, text="Bitrate:").grid(row=0, column=4, sticky="w")
 126 |         self.bitrate_var = tk.StringVar(value="500000")
 127 |         ttk.Entry(top, textvariable=self.bitrate_var, width=10).grid(row=0, column=5, padx=4)
 128 | 
 129 |         self.connect_btn = ttk.Button(top, text="Połącz", command=self._toggle_connect)
 130 |         self.connect_btn.grid(row=0, column=6, padx=6)
 131 | 
 132 |         self.conn_status_var = tk.StringVar(value="Rozłączony")
 133 |         self.conn_status_lbl = ttk.Label(top, textvariable=self.conn_status_var, foreground="red")
 134 |         self.conn_status_lbl.grid(row=0, column=7, padx=6)
 135 | 
 136 |         mid = ttk.Frame(self.root)
 137 |         mid.pack(fill="both", expand=False, padx=8, pady=4)
 138 | 
 139 |         left = ttk.Frame(mid)
 140 |         left.pack(side="left", fill="both", expand=True, padx=(0, 6))
 141 | 
 142 |         right = ttk.Frame(mid)
 143 |         right.pack(side="right", fill="both", expand=True, padx=(6, 0))
 144 | 
 145 |         self._build_controls_column(left)
 146 |         self._build_right_column(right)
 147 | 
 148 |         # Log CAN
 149 |         log_frame = ttk.LabelFrame(self.root, text="Log CAN i raport testów", padding=6)
 150 |         log_frame.pack(fill="both", expand=True, padx=8, pady=4)
 151 | 
 152 |         filters = ttk.Frame(log_frame)
 153 |         filters.pack(fill="x", pady=(0, 4))
 154 | 
 155 |         self.log_507_var = tk.BooleanVar(value=False)
 156 |         self.log_104_tx_var = tk.BooleanVar(value=False)
 157 |         self.log_other_var = tk.BooleanVar(value=False)
 158 | 
 159 |         ttk.Checkbutton(filters, text="Loguj 0x507 (100 Hz)", variable=self.log_507_var).pack(side="left", padx=4)
 160 |         ttk.Checkbutton(filters, text="Loguj TX 0x104", variable=self.log_104_tx_var).pack(side="left", padx=4)
 161 |         ttk.Checkbutton(filters, text="Loguj obce ramki", variable=self.log_other_var).pack(side="left", padx=4)
 162 |         ttk.Button(filters, text="Reset liczników", command=self._reset_counters).pack(side="right", padx=4)
 163 |         ttk.Button(filters, text="Wyczyść log", command=self._clear_log).pack(side="right", padx=4)
 164 | 
 165 |         self.log_text = tk.Text(log_frame, height=11, font=("Consolas", 9), state="disabled")
 166 |         scroll = ttk.Scrollbar(log_frame, orient="vertical", command=self.log_text.yview)
 167 |         self.log_text.configure(yscrollcommand=scroll.set)
 168 |         self.log_text.pack(side="left", fill="both", expand=True)
 169 |         scroll.pack(side="right", fill="y")
 170 | 
```

**Co robi ten fragment jako całość:** Układa 3 główne strefy aplikacji: górny pasek konfiguracji PCAN, środkowe dwie kolumny (sterowanie + telemetria/testy) oraz dolne okno logu z filtrami.

- **Linie 114–134 (pasek Połączenie CAN):** Pola Interfejs (domyślnie 'pcan'), Kanał ('PCAN_USBBUS1'), Bitrate ('500000'), przycisk 'Połącz/Rozłącz' i kolorowa etykieta statusu.
- **Linie 136–146 (kolumny left i right):** Dzieli środek okna na lewą kolumnę przycisków sterujących i prawą kolumnę telemetrii + automatycznych testów.
- **Linie 148–169 (Log CAN + checkboxy filtrujące):** Checkboxy pozwalają ukryć zalewające log ramki 100 Hz (`0x507`), wysyłki symulatora `0x104` lub obce ramki z pojazdu; obok przyciski 'Reset liczników' i 'Wyczyść log' oraz przewijane pole tekstowe Consolas.

#### `fccu_tester.py` (linie 171–293): Lewa kolumna sterowania ręcznego _build_controls_column()

**Kod źródłowy:** `fccu_tester.py` (linie 171–293)

```python
 171 |     def _build_controls_column(self, parent: ttk.Frame) -> None:
 172 |         # 1. System i zawory
 173 |         sys_box = ttk.LabelFrame(parent, text="1. System i zawory (0x510, 0x511, 0x512)", padding=6)
 174 |         sys_box.pack(fill="x", pady=3)
 175 | 
 176 |         ttk.Button(sys_box, text="RUNNING (0x510=1)", command=lambda: self._send_system_enable(1)).grid(
 177 |             row=0, column=0, padx=3, pady=2, sticky="ew"
 178 |         )
 179 |         ttk.Button(sys_box, text="STOPPED (0x510=0)", command=lambda: self._send_system_enable(0)).grid(
 180 |             row=0, column=1, padx=3, pady=2, sticky="ew"
 181 |         )
 182 |         ttk.Button(sys_box, text="Main Valve OPEN (0x511=1)", command=lambda: self._send_main_valve(1)).grid(
 183 |             row=1, column=0, padx=3, pady=2, sticky="ew"
 184 |         )
 185 |         ttk.Button(sys_box, text="Main Valve CLOSE (0x511=0)", command=lambda: self._send_main_valve(0)).grid(
 186 |             row=1, column=1, padx=3, pady=2, sticky="ew"
 187 |         )
 188 |         ttk.Button(sys_box, text="Manual PURGE (0x512=1)", command=self._send_manual_purge).grid(
 189 |             row=2, column=0, columnspan=2, padx=3, pady=2, sticky="ew"
 190 |         )
 191 |         sys_box.columnconfigure(0, weight=1)
 192 |         sys_box.columnconfigure(1, weight=1)
 193 | 
 194 |         # 2. Wentylator + PID
 195 |         fan_box = ttk.LabelFrame(parent, text="2. Wentylator + ustawienia PID / Flash (0x513, 0x520)", padding=6)
 196 |         fan_box.pack(fill="x", pady=3)
 197 | 
 198 |         ttk.Label(fan_box, text="PWM [%]:").grid(row=0, column=0, sticky="w")
 199 |         self.fan_duty_var = tk.StringVar(value="30")
 200 |         ttk.Entry(fan_box, textvariable=self.fan_duty_var, width=8).grid(row=0, column=1, padx=4, sticky="w")
 201 |         ttk.Button(fan_box, text="Wentylator ON (0x513)", command=lambda: self._send_fan_cmd(1)).grid(
 202 |             row=0, column=2, padx=3, sticky="ew"
 203 |         )
 204 |         ttk.Button(fan_box, text="Wentylator OFF (0x513)", command=lambda: self._send_fan_cmd(0)).grid(
 205 |             row=0, column=3, padx=3, sticky="ew"
 206 |         )
 207 | 
 208 |         ttk.Label(fan_box, text="Tryb:").grid(row=1, column=0, sticky="w", pady=(6, 0))
 209 |         self.fan_mode_var = tk.StringVar(value="0 - MANUAL")
 210 |         ttk.Combobox(
 211 |             fan_box, textvariable=self.fan_mode_var, values=list(FAN_MODE_MAP.keys()), state="readonly", width=13
 212 |         ).grid(row=1, column=1, padx=4, pady=(6, 0), sticky="w")
 213 | 
 214 |         pid_row = ttk.Frame(fan_box)
 215 |         pid_row.grid(row=1, column=2, columnspan=2, sticky="ew", pady=(6, 0))
 216 |         self.p_gain_var = tk.StringVar(value="10")
 217 |         self.i_gain_var = tk.StringVar(value="1")
 218 |         self.d_gain_var = tk.StringVar(value="0")
 219 |         for lbl, var in (("P:", self.p_gain_var), ("I:", self.i_gain_var), ("D:", self.d_gain_var)):
 220 |             ttk.Label(pid_row, text=lbl).pack(side="left")
 221 |             ttk.Entry(pid_row, textvariable=var, width=5).pack(side="left", padx=(1, 6))
 222 | 
 223 |         ttk.Button(fan_box, text="Wyślij ustawienia wentylatora (0x520)", command=self._send_fan_settings).grid(
 224 |             row=2, column=0, columnspan=4, pady=(6, 0), sticky="ew"
 225 |         )
 226 |         fan_box.columnconfigure(2, weight=1)
 227 |         fan_box.columnconfigure(3, weight=1)
 228 | 
 229 |         # 3. Ustawienia purge
 230 |         purge_box = ttk.LabelFrame(parent, text="3. Ustawienia Purge — działa gdy MAIN_VALVE=1 (0x521)", padding=6)
 231 |         purge_box.pack(fill="x", pady=3)
 232 | 
 233 |         ttk.Label(purge_box, text="Tryb purge:").grid(row=0, column=0, sticky="w")
 234 |         self.purge_mode_var = tk.StringVar(value="2 - BOTH")
 235 |         ttk.Combobox(
 236 |             purge_box, textvariable=self.purge_mode_var, values=list(PURGE_MODE_MAP.keys()), state="readonly", width=13
 237 |         ).grid(row=0, column=1, padx=4, sticky="w")
 238 | 
 239 |         ttk.Label(purge_box, text="Interwał [s]:").grid(row=0, column=2, sticky="w")
 240 |         self.purge_interval_var = tk.StringVar(value="10")
 241 |         ttk.Entry(purge_box, textvariable=self.purge_interval_var, width=8).grid(row=0, column=3, padx=4, sticky="w")
 242 | 
 243 |         ttk.Label(purge_box, text="Czas otwarcia [ms]:").grid(row=1, column=0, sticky="w", pady=(4, 0))
 244 |         self.purge_duration_var = tk.StringVar(value="100")
 245 |         ttk.Entry(purge_box, textvariable=self.purge_duration_var, width=8).grid(
 246 |             row=1, column=1, padx=4, pady=(4, 0), sticky="w"
 247 |         )
 248 | 
 249 |         ttk.Label(purge_box, text="Próg V_FC [mV]:").grid(row=1, column=2, sticky="w", pady=(4, 0))
 250 |         self.purge_v_thr_var = tk.StringVar(value="20000")
 251 |         ttk.Entry(purge_box, textvariable=self.purge_v_thr_var, width=8).grid(
 252 |             row=1, column=3, padx=4, pady=(4, 0), sticky="w"
 253 |         )
 254 | 
 255 |         ttk.Label(purge_box, text="Cooldown [s]:").grid(row=2, column=0, sticky="w", pady=(4, 0))
 256 |         self.purge_cooldown_var = tk.StringVar(value="5")
 257 |         ttk.Entry(purge_box, textvariable=self.purge_cooldown_var, width=8).grid(
 258 |             row=2, column=1, padx=4, pady=(4, 0), sticky="w"
 259 |         )
 260 | 
 261 |         ttk.Button(purge_box, text="Wyślij ustawienia purge (0x521)", command=self._send_valve_settings).grid(
 262 |             row=2, column=2, columnspan=2, padx=4, pady=(4, 0), sticky="ew"
 263 |         )
 264 |         purge_box.columnconfigure(3, weight=1)
 265 | 
 266 |         # 4. Symulator MCU 0x104
 267 |         mcu_box = ttk.LabelFrame(parent, text="4. Symulator MCU_ANALOG_FUEL_CELL (0x104 — test V_FC)", padding=6)
 268 |         mcu_box.pack(fill="x", pady=3)
 269 | 
 270 |         ttk.Label(mcu_box, text="Napięcie FC [V]:").grid(row=0, column=0, sticky="w")
 271 |         self.mcu_v_var = tk.StringVar(value="25.0")
 272 |         ttk.Entry(mcu_box, textvariable=self.mcu_v_var, width=8).grid(row=0, column=1, padx=4, sticky="w")
 273 | 
 274 |         self.mcu_sim_enable_var = tk.BooleanVar(value=False)
 275 |         ttk.Checkbutton(mcu_box, text="Nadawaj co 100 ms", variable=self.mcu_sim_enable_var).grid(
 276 |             row=0, column=2, padx=4, sticky="w"
 277 |         )
 278 |         ttk.Button(mcu_box, text="Wyślij 0x104 raz", command=self._send_mcu_fc_voltage).grid(
 279 |             row=0, column=3, padx=4, sticky="ew"
 280 |         )
 281 | 
 282 |         presets = ttk.Frame(mcu_box)
 283 |         presets.grid(row=1, column=0, columnspan=4, sticky="ew", pady=(5, 0))
 284 |         ttk.Button(presets, text="25.0 V (OK)", command=lambda: self.mcu_v_var.set("25.0")).pack(
 285 |             side="left", expand=True, fill="x", padx=2
 286 |         )
 287 |         ttk.Button(presets, text="18.0 V (<= próg -> PURGE)", command=lambda: self.mcu_v_var.set("18.0")).pack(
 288 |             side="left", expand=True, fill="x", padx=2
 289 |         )
 290 |         ttk.Button(presets, text="3.0 V (<5 V -> blokada)", command=lambda: self.mcu_v_var.set("3.0")).pack(
 291 |             side="left", expand=True, fill="x", padx=2
 292 |         )
 293 | 
```

**Co robi ten fragment jako całość:** Tworzy 4 panele przycisków pokrywające 100% ramek odbieranych przez FCCU (`0x510`–`0x513`, `0x520`, `0x521`, `0x104`).

- **Linie 172–192 (Panel 1: System i zawory):** Przyciski RUNNING (`0x510`=1), STOPPED (`0x510`=0), Main Valve OPEN/CLOSE (`0x511`) oraz Manual PURGE (`0x512`=1).
- **Linie 194–227 (Panel 2: Wentylator + PID / Flash):** Pole PWM [%] + przyciski ON/OFF (`0x513`) oraz lista wyboru trybu (MANUAL/LINEAR/PID) + pola P, I, D i przycisk wysyłki `0x520`.
- **Linie 229–264 (Panel 3: Ustawienia Purge `0x521`):** Tryb purge (TIME/VOLTAGE/BOTH), interwał [s], czas otwarcia [ms], próg V_FC [mV], cooldown [s] oraz przycisk wysyłki `0x521`.
- **Linie 266–292 (Panel 4: Symulator MCU `0x104`):** Pole napięcia FC [V], checkbox 'Nadawaj co 100 ms', przycisk jednorazowej wysyłki oraz 3 szybkie presety: 25,0 V (OK), 18,0 V (poniżej progu → wyzwala purge) i 3,0 V (<5 V → test blokady!).

#### `fccu_tester.py` (linie 294–351): Prawa kolumna _build_right_column() — telemetria na żywo i panel testów 1–7

**Kod źródłowy:** `fccu_tester.py` (linie 294–351)

```python
 294 |     def _build_right_column(self, parent: ttk.Frame) -> None:
 295 |         self.tel_vars: dict[str, tk.StringVar] = {}
 296 | 
 297 |         def add_row(box: ttk.LabelFrame, row: int, label: str, key: str, default: str = "---", bold: bool = False) -> None:
 298 |             ttk.Label(box, text=label).grid(row=row, column=0, sticky="w", padx=4, pady=1)
 299 |             var = tk.StringVar(value=default)
 300 |             self.tel_vars[key] = var
 301 |             font = ("Consolas", 10, "bold") if bold else ("Consolas", 10)
 302 |             ttk.Label(box, textvariable=var, font=font).grid(row=row, column=1, sticky="e", padx=4, pady=1)
 303 | 
 304 |         b_tel = ttk.LabelFrame(parent, text="Telemetria na żywo (0x500, 0x502–0x507)", padding=6)
 305 |         b_tel.pack(fill="x", pady=3)
 306 |         b_tel.columnconfigure(1, weight=1)
 307 | 
 308 |         add_row(b_tel, 0, "Stan FCCU (0x500):", "state", bold=True)
 309 |         add_row(b_tel, 1, "Zawory MAIN / PURGE:", "valves", bold=True)
 310 |         add_row(b_tel, 2, "Licznik purge / ostatni:", "purge_stats")
 311 |         add_row(b_tel, 3, "Wentylator (STATE / DUTY):", "fan_status", bold=True)
 312 |         add_row(b_tel, 4, "Całkowite H2 (0x506):", "h2_total", bold=True)
 313 |         add_row(b_tel, 5, "Przepływ H2 (0x507):", "h2_flow", bold=True)
 314 |         add_row(b_tel, 6, "Częstotliwość RX 0x507:", "hz_507", bold=True)
 315 |         add_row(b_tel, 7, "Ciśnienia / Wyciek (0x502):", "flow_press")
 316 |         add_row(b_tel, 8, "Termistor FC — GPIO10 (0x504):", "fc_temp", bold=True)
 317 |         add_row(b_tel, 9, "BME280 T / RH / P (0x504):", "bme280")
 318 |         add_row(b_tel, 10, "Moc FC / DCDC (0x503):", "power")
 319 | 
 320 |         b_auto = ttk.LabelFrame(parent, text="Automatyczna weryfikacja wszystkich funkcji (PASS / FAIL)", padding=6)
 321 |         b_auto.pack(fill="both", expand=True, pady=3)
 322 |         b_auto.columnconfigure(1, weight=1)
 323 | 
 324 |         btn_row1 = ttk.Frame(b_auto)
 325 |         btn_row1.grid(row=0, column=0, columnspan=2, sticky="ew", pady=(0, 4))
 326 |         ttk.Button(btn_row1, text="Uruchom testy 1–6", command=self._start_auto_tests).pack(
 327 |             side="left", expand=True, fill="x", padx=2
 328 |         )
 329 |         ttk.Button(btn_row1, text="Przerwij", command=self._abort_auto_tests).pack(side="left", padx=2)
 330 | 
 331 |         btn_row2 = ttk.Frame(b_auto)
 332 |         btn_row2.grid(row=1, column=0, columnspan=2, sticky="ew", pady=(0, 6))
 333 |         ttk.Button(btn_row2, text="7a. Zapisz preset do Flash", command=self._save_flash_preset).pack(
 334 |             side="left", expand=True, fill="x", padx=2
 335 |         )
 336 |         ttk.Button(btn_row2, text="7b. Sprawdź po restarcie zasilania", command=self._verify_flash_after_reboot).pack(
 337 |             side="left", expand=True, fill="x", padx=2
 338 |         )
 339 | 
 340 |         self.auto_progress_var = tk.StringVar(value=self.auto_progress_text)
 341 |         ttk.Label(b_auto, textvariable=self.auto_progress_var, foreground="#004488").grid(
 342 |             row=2, column=0, columnspan=2, sticky="w", padx=4, pady=(0, 4)
 343 |         )
 344 | 
 345 |         self.test_lbls: dict[str, ttk.Label] = {}
 346 |         for idx, (key, title) in enumerate(TEST_SPECS, start=3):
 347 |             ttk.Label(b_auto, text=title).grid(row=idx, column=0, sticky="w", padx=4, pady=1)
 348 |             lbl = ttk.Label(b_auto, text="OCZEKUJE", font=("Consolas", 9, "bold"), foreground="#555555")
 349 |             lbl.grid(row=idx, column=1, sticky="e", padx=4, pady=1)
 350 |             self.test_lbls[key] = lbl
 351 | 
```

**Co robi ten fragment jako całość:** Wyświetla 11 wierszy aktualnych odczytów z płytki oraz sterowanie automatyczną weryfikacją PASS/FAIL.

- **Linie 295–318 (Telemetria na żywo):** 11 wierszy odświeżanych 10x/s: stan `0x500`, zawory, statystyki purge, wentylator, całkowite H2 (`0x506`), przepływ H2 (`0x507`), zmierzona częstotliwość Hz ramki `0x507`, ciśnienia/wyciek (`0x502`), termistor FC `GPIO10` (`0x504`), BME280 (`0x504`) i moc (`0x503`).
- **Linie 320–350 (Panel Automatycznej Weryfikacji):** Przyciski 'Uruchom testy 1–6', 'Przerwij', '7a. Zapisz preset do Flash', '7b. Sprawdź po restarcie zasilania', pasek postępu oraz 7 kolorowych etykiet statusu.

#### `fccu_tester.py` (linie 352–396): Łączenie i rozłączanie z magistralą CAN (_toggle_connect, _connect, _disconnect)

**Kod źródłowy:** `fccu_tester.py` (linie 352–396)

```python
 352 |     # ------------------------------------------------------------------
 353 |     # Połączenie CAN
 354 |     # ------------------------------------------------------------------
 355 |     def _toggle_connect(self) -> None:
 356 |         if self.bus is None:
 357 |             self._connect()
 358 |         else:
 359 |             self._disconnect()
 360 | 
 361 |     def _connect(self) -> None:
 362 |         try:
 363 |             iface = self.iface_var.get().strip()
 364 |             channel = self.channel_var.get().strip()
 365 |             bitrate = int(self.bitrate_var.get().strip())
 366 | 
 367 |             self.bus = can.Bus(interface=iface, channel=channel, bitrate=bitrate)
 368 |             self.running = True
 369 |             self.rx_thread = threading.Thread(target=self._rx_loop, daemon=True)
 370 |             self.rx_thread.start()
 371 |             self.mcu_tx_thread = threading.Thread(target=self._mcu_sim_loop, daemon=True)
 372 |             self.mcu_tx_thread.start()
 373 | 
 374 |             self.connect_btn.configure(text="Rozłącz")
 375 |             self.conn_status_var.set(f"Połączono ({channel})")
 376 |             self.conn_status_lbl.configure(foreground="green")
 377 |             self._log(f"[CAN] Połączono: {iface} / {channel} @ {bitrate} bps")
 378 |         except Exception as exc:
 379 |             self.bus = None
 380 |             messagebox.showerror("Błąd połączenia CAN", str(exc))
 381 | 
 382 |     def _disconnect(self) -> None:
 383 |         self._abort_auto_tests()
 384 |         self.running = False
 385 |         self.mcu_sim_enable_var.set(False)
 386 |         if self.bus is not None:
 387 |             try:
 388 |                 self.bus.shutdown()
 389 |             except Exception:
 390 |                 pass
 391 |             self.bus = None
 392 |         self.connect_btn.configure(text="Połącz")
 393 |         self.conn_status_var.set("Rozłączony")
 394 |         self.conn_status_lbl.configure(foreground="red")
 395 |         self._log("[CAN] Rozłączono")
 396 | 
```

**Co robi ten fragment jako całość:** Otwiera adapter CAN przez python-can i bezpiecznie uruchamia/zatrzymuje wątki tła.

- **Linie 355–380 (`_toggle_connect`, `_connect`):** Tworzy obiekt can.`Bus(interface, channel, bitrate)`, uruchamia dwa wątki demony (`_rx_loop` i `_mcu_sim_loop`), zmienia przycisk na 'Rozłącz' i kolor na zielony. W razie błędu (np. brak wpiętego PCAN-USB) pokazuje okienko błędu.
- **Linie 382–395 (`_disconnect`):** Przerywa ewentualne testy, zatrzymuje pętle (`self.running` = False), zamyka magistralę przez `bus.shutdown`() i resetuje status na 'Rozłączony'.

#### `fccu_tester.py` (linie 397–489): Nadawanie wszystkich ramek CAN (_send_raw, _send_*, _mcu_sim_loop)

**Kod źródłowy:** `fccu_tester.py` (linie 397–489)

```python
 397 |     # ------------------------------------------------------------------
 398 |     # Nadawanie CAN (bezpośrednio wg DBC, Extended ID)
 399 |     # ------------------------------------------------------------------
 400 |     def _send_raw(self, frame_id: int, data: bytes, desc: str, log_tx: bool = True) -> bool:
 401 |         if self.bus is None:
 402 |             self._log("[BŁĄD] Najpierw połącz się z magistralą CAN.")
 403 |             return False
 404 |         try:
 405 |             frame = can.Message(arbitration_id=frame_id, data=data, is_extended_id=True)
 406 |             self.bus.send(frame)
 407 |             if log_tx:
 408 |                 hex_str = " ".join(f"{b:02X}" for b in data)
 409 |                 self._log(f"TX | ID=0x{frame_id:03X} | DLC={len(data)} | {hex_str} | {desc}")
 410 |             return True
 411 |         except Exception as exc:
 412 |             self._log(f"[BŁĄD TX 0x{frame_id:03X}] {exc}")
 413 |             return False
 414 | 
 415 |     def _send_system_enable(self, val: int) -> bool:
 416 |         return self._send_raw(0x510, struct.pack("<B", 1 if val else 0), f"CMD_SYSTEM_ENABLE={1 if val else 0}")
 417 | 
 418 |     def _send_main_valve(self, val: int) -> bool:
 419 |         return self._send_raw(0x511, struct.pack("<B", 1 if val else 0), f"CMD_MAIN_VALVE={1 if val else 0}")
 420 | 
 421 |     def _send_manual_purge(self) -> bool:
 422 |         return self._send_raw(0x512, struct.pack("<B", 1), "CMD_MANUAL_PURGE=1")
 423 | 
 424 |     def _send_fan_cmd(self, fan_on: int, duty_override: int | None = None) -> bool:
 425 |         try:
 426 |             duty = duty_override if duty_override is not None else int(self.fan_duty_var.get().strip())
 427 |             duty = max(0, min(100, duty))
 428 |         except ValueError:
 429 |             self._log("[BŁĄD] Nieprawidłowa wartość PWM [%]")
 430 |             return False
 431 |         on_b = 1 if fan_on else 0
 432 |         duty_b = duty if on_b else 0
 433 |         return self._send_raw(0x513, struct.pack("<BB", on_b, duty_b), f"FAN_ON={on_b} DUTY={duty_b}%")
 434 | 
 435 |     def _send_fan_settings(
 436 |             self,
 437 |             mode: int | None = None,
 438 |             p: int | None = None,
 439 |             i: int | None = None,
 440 |             d: int | None = None,
 441 |     ) -> bool:
 442 |         try:
 443 |             m = FAN_MODE_MAP[self.fan_mode_var.get()] if mode is None else mode
 444 |             pg = max(0, min(1000, int(self.p_gain_var.get().strip()) if p is None else p))
 445 |             ig = max(0, min(1000, int(self.i_gain_var.get().strip()) if i is None else i))
 446 |             dg = max(0, min(1000, int(self.d_gain_var.get().strip()) if d is None else d))
 447 |         except ValueError:
 448 |             self._log("[BŁĄD] Nieprawidłowe nastawy PID")
 449 |             return False
 450 |         data = struct.pack("<BBHHH", m & 0x03, 0, pg, ig, dg)
 451 |         return self._send_raw(0x520, data, f"FAN_MODE={m} P={pg} I={ig} D={dg}")
 452 | 
 453 |     def _send_valve_settings(
 454 |             self,
 455 |             interval_s: int | None = None,
 456 |             duration_ms: int | None = None,
 457 |             mode: int | None = None,
 458 |             v_thr_mv: int | None = None,
 459 |             cooldown_s: int | None = None,
 460 |     ) -> bool:
 461 |         try:
 462 |             iv = int(self.purge_interval_var.get().strip()) if interval_s is None else interval_s
 463 |             du = int(self.purge_duration_var.get().strip()) if duration_ms is None else duration_ms
 464 |             mo = PURGE_MODE_MAP[self.purge_mode_var.get()] if mode is None else mode
 465 |             vt = int(self.purge_v_thr_var.get().strip()) if v_thr_mv is None else v_thr_mv
 466 |             cd = int(self.purge_cooldown_var.get().strip()) if cooldown_s is None else cooldown_s
 467 |         except ValueError:
 468 |             self._log("[BŁĄD] Nieprawidłowe parametry purge")
 469 |             return False
 470 |         data = struct.pack("<hHBHB", iv, du, mo & 0xFF, vt, cd & 0xFF)
 471 |         return self._send_raw(0x521, data, f"MODE={mo} INT={iv}s DUR={du}ms THR={vt}mV CD={cd}s")
 472 | 
 473 |     def _send_mcu_fc_voltage(self, voltage_v: float | None = None, log_tx: bool = True) -> bool:
 474 |         try:
 475 |             fc_v = float(self.mcu_v_var.get().strip().replace(",", ".")) if voltage_v is None else float(voltage_v)
 476 |         except ValueError:
 477 |             if log_tx:
 478 |                 self._log("[BŁĄD] Nieprawidłowe napięcie FC [V]")
 479 |             return False
 480 |         raw_v = max(-32768, min(32767, int(round(fc_v * 500.0))))
 481 |         data = struct.pack("<hhHh", 0, raw_v, 0, 0)
 482 |         return self._send_raw(0x104, data, f"MCU FC_V={fc_v:.3f} V ({raw_v} mV)", log_tx=log_tx)
 483 | 
 484 |     def _mcu_sim_loop(self) -> None:
 485 |         while self.running:
 486 |             if self.mcu_sim_enable_var.get() and not self.auto_test_running:
 487 |                 self._send_mcu_fc_voltage(log_tx=self.log_104_tx_var.get())
 488 |             time.sleep(0.1)
 489 | 
```

**Co robi ten fragment jako całość:** Pakuje pola z formularzy w dokładne ciągi bajtów little-endian zgodne z plikiem DBC i wysyła jako 29-bitowe ramki Extended ID.

- **Linie 400–413 (`_send_raw`):** Wspólna funkcja wysyłkowa: tworzy can.`Message(..., is_extended_id=True)`, wysyła przez `self.bus.send`() i zapisuje czytelny wiersz TX z bajtami HEX w logu.
- **Linie 415–433 (`_send_system_enable`, `_send_main_valve`, `_send_manual_purge`, `_send_fan_cmd`):** Pakują: `0x510` (<B, 1 bajt), `0x511` (<B, 1 bajt), `0x512` (<B = 1), `0x513` (<BB = on + duty przycięte do 0..100).
- **Linie 435–471 (`_send_fan_settings`, `_send_valve_settings`):** `0x520` pakuje <BBHHH (tryb, bajt wyrównania 0, P, I, D — 8 bajtów). `0x521` pakuje <hHBHB (int16 interwał, uint16 czas ms, uint8 tryb, uint16 próg mV, uint8 cooldown — 8 bajtów).
- **Linie 473–488 (`_send_mcu_fc_voltage`, `_mcu_sim_loop`):** `0x104`: przelicza wolty na skalę DBC 0,002 V mnożąc przez 500 (`fc_v` × 500.0 → int16 `raw_v`, bo 1 LSB = 2 mV — dokładnie odwrotnie do × 2 w `fccu_can.c`!) i pakuje w 2. polu struktury <hhHh. Wątek `_mcu_sim_loop` wysyła ją co 0,1 s, gdy zaznaczono checkbox.

#### `fccu_tester.py` (linie 490–578): Wątek odbiorczy _rx_loop() — dekodowanie ramek 0x500–0x507 w czasie rzeczywistym

**Kod źródłowy:** `fccu_tester.py` (linie 490–578)

```python
 490 |     # ------------------------------------------------------------------
 491 |     # Odbiór CAN (bezpośrednio wg DBC)
 492 |     # ------------------------------------------------------------------
 493 |     def _rx_loop(self) -> None:
 494 |         while self.running and self.bus is not None:
 495 |             try:
 496 |                 msg = self.bus.recv(timeout=0.05)
 497 |             except Exception as exc:
 498 |                 self._log(f"[BŁĄD RX] {exc}")
 499 |                 time.sleep(0.2)
 500 |                 continue
 501 | 
 502 |             if msg is None:
 503 |                 continue
 504 | 
 505 |             now = time.monotonic()
 506 |             fid = msg.arbitration_id
 507 |             data = bytes(msg.data)
 508 | 
 509 |             if fid not in FCCU_RX_IDS and not self.log_other_var.get():
 510 |                 continue
 511 | 
 512 |             decoded_txt = ""
 513 |             with self.lock:
 514 |                 if fid == 0x500 and len(data) >= 2:
 515 |                     b0, duty = data[0], data[1]
 516 |                     st = b0 & 0x0F
 517 |                     mv = (b0 >> 4) & 0x01
 518 |                     pv = (b0 >> 5) & 0x01
 519 |                     fs = (b0 >> 6) & 0x01
 520 | 
 521 |                     self.telemetry["state"] = st
 522 |                     self.telemetry["main_valve"] = mv
 523 |                     if pv == 1 and self.telemetry["prev_purge_valve"] == 0:
 524 |                         self.telemetry["purge_count"] += 1
 525 |                         self.telemetry["last_purge_ts"] = now
 526 |                     self.telemetry["prev_purge_valve"] = pv
 527 |                     self.telemetry["purge_valve"] = pv
 528 |                     self.telemetry["fan_state"] = fs
 529 |                     self.telemetry["fan_duty"] = duty
 530 |                     self.telemetry["last_rx_500"] = now
 531 |                     decoded_txt = f" | STATE={st} MAIN={mv} PURGE={pv} FAN={fs}/{duty}%"
 532 | 
 533 |                 elif fid == 0x502 and len(data) >= 6:
 534 |                     lp, hp, lk = struct.unpack("<HHh", data[:6])
 535 |                     self.telemetry["h2_lp"] = lp * 0.01
 536 |                     self.telemetry["h2_hp"] = hp * 0.01
 537 |                     self.telemetry["leakage_v"] = lk * 0.01
 538 |                     decoded_txt = f" | LP={lp*0.01:.2f} HP={hp*0.01:.2f} LK={lk*0.01:.2f}"
 539 | 
 540 |                 elif fid == 0x503 and len(data) >= 8:
 541 |                     fv, fa, dv, da = struct.unpack("<hhhh", data[:8])
 542 |                     self.telemetry["fc_v"] = fv * 0.01
 543 |                     self.telemetry["fc_a"] = fa * 0.01
 544 |                     self.telemetry["dcdc_v"] = dv * 0.01
 545 |                     self.telemetry["dcdc_a"] = da * 0.01
 546 |                     decoded_txt = f" | FC={fv*0.01:.2f}V/{fa*0.01:.2f}A"
 547 | 
 548 |                 elif fid == 0x504 and len(data) >= 8:
 549 |                     ft, at, ah, ap = struct.unpack("<hhHH", data[:8])
 550 |                     self.telemetry["fc_temp_c"] = ft * 0.01
 551 |                     self.telemetry["amb_temp_c"] = at * 0.01
 552 |                     self.telemetry["amb_hum"] = ah * 0.01
 553 |                     self.telemetry["amb_press"] = ap * 0.1
 554 |                     self.telemetry["count_504"] += 1
 555 |                     self.telemetry["last_rx_504"] = now
 556 |                     decoded_txt = f" | FC_T={ft*0.01:.2f}C AMB={at*0.01:.2f}C {ah*0.01:.1f}% {ap*0.01:.1f}hPa"
 557 | 
 558 |                 elif fid == 0x506 and len(data) >= 4:
 559 |                     (vol_raw,) = struct.unpack("<I", data[:4])
 560 |                     self.telemetry["h2_total"] = vol_raw * 0.001
 561 |                     self.telemetry["count_506"] += 1
 562 |                     self.telemetry["last_rx_506"] = now
 563 |                     decoded_txt = f" | H2_TOTAL={vol_raw*0.001:.3f} Ln"
 564 | 
 565 |                 elif fid == 0x507 and len(data) >= 4:
 566 |                     (fl_raw,) = struct.unpack("<I", data[:4])
 567 |                     self.telemetry["h2_flow"] = fl_raw * 0.001
 568 |                     self.telemetry["count_507"] += 1
 569 |                     self.telemetry["last_rx_507"] = now
 570 |                     self.rx_507_times.append(now)
 571 |                     decoded_txt = f" | H2_FLOW={fl_raw*0.001:.3f} Ln/min"
 572 | 
 573 |             if fid == 0x507 and not self.log_507_var.get():
 574 |                 continue
 575 | 
 576 |             hex_str = " ".join(f"{b:02X}" for b in data)
 577 |             self._log(f"RX | ID=0x{fid:03X} | DLC={len(data)} | {hex_str}{decoded_txt}")
 578 | 
```

**Co robi ten fragment jako całość:** Nieprzerwanie nasłuchuje magistrali CAN, rozpakowuje wszystkie ramki FCCU pod zamkiem `self.lock` i mierzy częstotliwość `0x507` oraz liczbę przedmuchów.

- **Linie 493–511 (pętla recv + filtr):** Odbiera ramki z timeoutem 50 ms; obce ID (spoza `0x500`–`0x507`) są ignorowane, chyba że zaznaczono 'Loguj obce ramki'.
- **Linie 514–531 (`0x500` `FCCU_STATE`):** Rozbija bajt 0 maskami bitowymi: bity 0..3 = stan, bit 4 = `main_valve`, bit 5 = `purge_valve`, bit 6 = `fan_state`; bajt 1 = `fan_duty`. Wykrywa zbocze narastające purge (0 → 1), zwiększając `purge_count` i zapisując czas ostatniego przedmuchu!
- **Linie 533–556 (`0x502`, `0x503`, `0x504`):** Rozpakowuje ciśnienia LP/HP/wyciek (`<HHh` × 0,01), napięcia/prądy (`<hhhh` × 0,01) oraz temperaturę FC i dane BME280 (`<hhHH`).
- **Linie 558–577 (`0x506`, `0x507` i logowanie):** `0x506` i `0x507` rozpakowuje jako uint32 (`<I`) i mnoży przez 0,001 (dokładna skala 0,001 Ln i 0,001 Ln/min!). Dla `0x507` dopisuje znacznik czasu do `rx_507_times`; pomija druk w logu, jeśli odznaczono 'Loguj `0x507`'.

#### `fccu_tester.py` (linie 579–647): Pomocniki testów automatycznych (_snapshot, _sleep_abortable, _inject_104_for, _wait_condition)

**Kod źródłowy:** `fccu_tester.py` (linie 579–647)

```python
 579 |     # ------------------------------------------------------------------
 580 |     # Automatyczne testy 1–6 + 7a/7b (Flash)
 581 |     # ------------------------------------------------------------------
 582 |     def _set_test_status(self, key: str, text: str, color: str) -> None:
 583 |         with self.lock:
 584 |             self.test_status[key] = (text, color)
 585 | 
 586 |     def _set_progress(self, text: str) -> None:
 587 |         with self.lock:
 588 |             self.auto_progress_text = text
 589 | 
 590 |     def _snapshot(self) -> tuple[dict, float]:
 591 |         now = time.monotonic()
 592 |         with self.lock:
 593 |             t = dict(self.telemetry)
 594 |             while self.rx_507_times and (now - self.rx_507_times[0]) > 1.0:
 595 |                 self.rx_507_times.popleft()
 596 |             hz = float(len(self.rx_507_times))
 597 |         return t, hz
 598 | 
 599 |     def _sleep_abortable(self, seconds: float) -> bool:
 600 |         end = time.monotonic() + seconds
 601 |         while time.monotonic() < end:
 602 |             if self.auto_test_stop.is_set() or not self.running:
 603 |                 return False
 604 |             time.sleep(0.05)
 605 |         return True
 606 | 
 607 |     def _inject_104_for(self, voltage_v: float, duration_s: float) -> bool:
 608 |         end = time.monotonic() + duration_s
 609 |         while time.monotonic() < end:
 610 |             if self.auto_test_stop.is_set() or not self.running:
 611 |                 return False
 612 |             self._send_mcu_fc_voltage(voltage_v=voltage_v, log_tx=self.log_104_tx_var.get())
 613 |             time.sleep(0.1)
 614 |         return True
 615 | 
 616 |     def _wait_condition(self, predicate, timeout_s: float) -> bool:
 617 |         end = time.monotonic() + timeout_s
 618 |         while time.monotonic() < end:
 619 |             if self.auto_test_stop.is_set() or not self.running:
 620 |                 return False
 621 |             t, hz = self._snapshot()
 622 |             if predicate(t, hz):
 623 |                 return True
 624 |             time.sleep(0.05)
 625 |         return False
 626 | 
 627 |     def _start_auto_tests(self) -> None:
 628 |         if self.bus is None:
 629 |             messagebox.showwarning("Brak połączenia", "Najpierw połącz się z magistralą CAN.")
 630 |             return
 631 |         if self.auto_test_running:
 632 |             return
 633 | 
 634 |         self.mcu_sim_enable_var.set(False)
 635 |         self.auto_test_stop.clear()
 636 |         self.auto_test_running = True
 637 |         for key, _ in TEST_SPECS[:6]:
 638 |             self._set_test_status(key, "OCZEKUJE", "#555555")
 639 | 
 640 |         self.auto_test_thread = threading.Thread(target=self._run_auto_tests, daemon=True)
 641 |         self.auto_test_thread.start()
 642 | 
 643 |     def _abort_auto_tests(self) -> None:
 644 |         if self.auto_test_running:
 645 |             self.auto_test_stop.set()
 646 |             self._set_progress("Przerywanie testów...")
 647 | 
```

**Co robi ten fragment jako całość:** Budulce sprawiające, że testy automatyczne można w każdej chwili przerwać i nie powodują wyścigów wątków.

- **Linie 590–597 (`_snapshot`):** Pod zamkiem Lock tworzy spójną kopię słownika telemetrii, wyrzuca z `rx_507_times` wpisy starsze niż 1,0 s i zwraca dokładną aktualną częstotliwość Hz ramki `0x507`!
- **Linie 599–625 (`_sleep_abortable`, `_inject_104_for`, `_wait_condition`):** Śpią/nadają `0x104`/czekają na warunek w krokach co 50–100 ms, stale sprawdzając flagę przerwania `auto_test_stop`.
- **Linie 627–646 (`_start_auto_tests`, `_abort_auto_tests`):** Resetuje etykiety testów 1–6 i odpala `_run_auto_tests` w osobnym wątku w tle.

#### `fccu_tester.py` (linie 648–782): Automatyczny scenariusz odbiorczy _run_auto_tests() — testy 1 do 6

**Kod źródłowy:** `fccu_tester.py` (linie 648–782)

```python
 648 |     def _run_auto_tests(self) -> None:
 649 |         self._log("========== START AUTOMATYCZNYCH TESTÓW FCCU (1–6) ==========")
 650 |         try:
 651 |             # TEST 1: Auto-start STATE_INIT -> STATE_RUNNING (bez wysyłania 0x510=1)
 652 |             self._set_progress("Test 1/6: Sprawdzanie auto-startu w RUNNING (0x500)...")
 653 |             self._set_test_status("t1_boot", "W TOKU...", "#AA6600")
 654 |             ok_rx = self._wait_condition(lambda t, _: t["last_rx_500"] is not None, timeout_s=2.5)
 655 |             t, _ = self._snapshot()
 656 |             if ok_rx and t["state"] == 2:
 657 |                 self._set_test_status("t1_boot", "PASS (RUNNING=2)", "green")
 658 |             elif ok_rx:
 659 |                 self._set_test_status("t1_boot", f"UWAGA (STATE={t['state']})", "#CC6600")
 660 |                 self._send_system_enable(1)
 661 |                 self._sleep_abortable(0.3)
 662 |             else:
 663 |                 self._set_test_status("t1_boot", "FAIL (brak 0x500)", "red")
 664 |                 self._set_progress("Przerwano: brak komunikacji 0x500 z FCCU")
 665 |                 return
 666 | 
 667 |             # TEST 2: 0x506 (1 Hz) + 0x507 (~100 Hz)
 668 |             self._set_progress("Test 2/6: Pomiar częstotliwości 0x506 i 0x507 (1.6 s)...")
 669 |             self._set_test_status("t2_flow", "W TOKU...", "#AA6600")
 670 |             t0, _ = self._snapshot()
 671 |             c506_start = t0["count_506"]
 672 |             if not self._sleep_abortable(1.6):
 673 |                 return
 674 |             t1, hz507 = self._snapshot()
 675 |             got_506 = (t1["count_506"] - c506_start) >= 1
 676 |             if got_506 and hz507 >= 50.0:
 677 |                 self._set_test_status("t2_flow", f"PASS (0x507={hz507:.0f} Hz)", "green")
 678 |             else:
 679 |                 self._set_test_status("t2_flow", f"FAIL (506={got_506}, 507={hz507:.0f}Hz)", "red")
 680 | 
 681 |             # TEST 3: Termistor FC 0x504
 682 |             self._set_progress("Test 3/6: Sprawdzanie ramki 0x504 (termistor FC)...")
 683 |             self._set_test_status("t3_temp", "W TOKU...", "#AA6600")
 684 |             t_env, _ = self._snapshot()
 685 |             if t_env["last_rx_504"] is not None:
 686 |                 fc_t = t_env["fc_temp_c"]
 687 |                 if fc_t != 0.0:
 688 |                     self._set_test_status("t3_temp", f"PASS ({fc_t:.2f} °C)", "green")
 689 |                 else:
 690 |                     self._set_test_status("t3_temp", "UWAGA (0.00 °C — brak/odpięty czujnik)", "#CC6600")
 691 |             else:
 692 |                 self._set_test_status("t3_temp", "FAIL (brak 0x504)", "red")
 693 | 
 694 |             # TEST 4: Wentylator 30% + STOPPED -> RUNNING resume
 695 |             self._set_progress("Test 4/6: Wentylator 30%, STOPPED -> RUNNING...")
 696 |             self._set_test_status("t4_fan", "W TOKU...", "#AA6600")
 697 |             self._send_fan_settings(mode=0, p=10, i=1, d=0)
 698 |             self._sleep_abortable(0.15)
 699 |             self._send_fan_cmd(1, duty_override=30)
 700 |             ok_on = self._wait_condition(
 701 |                 lambda t, _: t["state"] == 2 and t["fan_state"] == 1 and t["fan_duty"] == 30, 1.5
 702 |             )
 703 |             self._send_system_enable(0)
 704 |             ok_stop = self._wait_condition(
 705 |                 lambda t, _: t["state"] == 3 and t["fan_duty"] == 0 and t["main_valve"] == 0, 1.5
 706 |             )
 707 |             self._send_system_enable(1)
 708 |             ok_resume = self._wait_condition(
 709 |                 lambda t, _: t["state"] == 2 and t["fan_state"] == 1 and t["fan_duty"] == 30, 1.5
 710 |             )
 711 |             if ok_on and ok_stop and ok_resume:
 712 |                 self._set_test_status("t4_fan", "PASS (30% -> 0% -> 30%)", "green")
 713 |             else:
 714 |                 self._set_test_status("t4_fan", f"FAIL (on={ok_on} stop={ok_stop} res={ok_resume})", "red")
 715 | 
 716 |             # TEST 5: Blokada auto-purge przy MAIN_VALVE = 0
 717 |             self._set_progress("Test 5/6: Blokada auto-purge przy MAIN_VALVE=0 (3.5 s)...")
 718 |             self._set_test_status("t5_lock", "W TOKU...", "#AA6600")
 719 |             self._send_main_valve(0)
 720 |             self._send_valve_settings(interval_s=2, duration_ms=100, mode=2, v_thr_mv=20000, cooldown_s=2)
 721 |             if not self._sleep_abortable(0.3):
 722 |                 return
 723 |             t_b, _ = self._snapshot()
 724 |             p_b = t_b["purge_count"]
 725 |             if not self._inject_104_for(18.0, 3.5):
 726 |                 return
 727 |             t_a, _ = self._snapshot()
 728 |             purges_closed = t_a["purge_count"] - p_b
 729 |             if purges_closed == 0:
 730 |                 self._set_test_status("t5_lock", "PASS (0 przedmuchów)", "green")
 731 |             else:
 732 |                 self._set_test_status("t5_lock", f"FAIL (wykonał {purges_closed} purge!)", "red")
 733 | 
 734 |             # TEST 6: Auto-purge przy MAIN_VALVE = 1 (VOLTAGE 18V, blokada <5V, TIME 2s)
 735 |             self._set_progress("Test 6/6: Auto-purge przy MAIN_VALVE=1 (V_FC=18V, 3V, TIME)...")
 736 |             self._set_test_status("t6_purge", "W TOKU...", "#AA6600")
 737 | 
 738 |             self._send_valve_settings(interval_s=0, duration_ms=100, mode=1, v_thr_mv=20000, cooldown_s=2)
 739 |             self._sleep_abortable(0.15)
 740 |             self._send_main_valve(1)
 741 |             self._sleep_abortable(0.15)
 742 | 
 743 |             t_v1, _ = self._snapshot()
 744 |             p_v1 = t_v1["purge_count"]
 745 |             if not self._inject_104_for(18.0, 3.5):
 746 |                 return
 747 |             t_v2, _ = self._snapshot()
 748 |             ok_v_trig = (t_v2["purge_count"] - p_v1) >= 1
 749 | 
 750 |             self._sleep_abortable(0.2)
 751 |             t_low1, _ = self._snapshot()
 752 |             p_low1 = t_low1["purge_count"]
 753 |             if not self._inject_104_for(3.0, 2.8):
 754 |                 return
 755 |             t_low2, _ = self._snapshot()
 756 |             ok_v_guard = (t_low2["purge_count"] - p_low1) == 0
 757 | 
 758 |             self._send_valve_settings(interval_s=2, duration_ms=100, mode=0, v_thr_mv=20000, cooldown_s=5)
 759 |             self._sleep_abortable(0.15)
 760 |             t_tm1, _ = self._snapshot()
 761 |             p_tm1 = t_tm1["purge_count"]
 762 |             if not self._sleep_abortable(3.0):
 763 |                 return
 764 |             t_tm2, _ = self._snapshot()
 765 |             ok_time_trig = (t_tm2["purge_count"] - p_tm1) >= 1
 766 | 
 767 |             self._send_main_valve(0)
 768 | 
 769 |             if ok_v_trig and ok_v_guard and ok_time_trig:
 770 |                 self._set_test_status("t6_purge", "PASS (V_FC + <5V + TIME)", "green")
 771 |             else:
 772 |                 self._set_test_status(
 773 |                     "t6_purge", f"FAIL (V={ok_v_trig} <5V={ok_v_guard} T={ok_time_trig})", "red"
 774 |                 )
 775 | 
 776 |             self._set_progress("Zakończono testy 1–6. Teraz możesz wykonać Test 7 (Flash).")
 777 |             self._log("========== KONIEC TESTÓW 1–6 ==========")
 778 |         finally:
 779 |             if self.bus is not None and self.running:
 780 |                 self._send_main_valve(0)
 781 |             self.auto_test_running = False
 782 | 
```

**Co robi ten fragment jako całość:** Sekwencja 6 testów sprawdzających na żywej płytce niemal każdą funkcję firmware'u w niecałe 20 sekund.

- **Linie 651–665 (Test 1: Auto-start INIT → RUNNING):** Czeka maks. 2,5 s na ramkę `0x500` i sprawdza, czy płytka sama weszła w STATE=2 (RUNNING).
- **Linie 667–679 (Test 2: Przepływ `0x506` 1 Hz + `0x507` ~100 Hz):** Mierzy ruch przez 1,6 s: wymaga co najmniej jednej ramki `0x506` oraz częstotliwości `0x507` >= 50 Hz.
- **Linie 681–692 (Test 3: Termistor FC `0x504`):** Sprawdza obecność ramki `0x504` i odróżnia realny odczyt (PASS) od 0,00°C (UWAGA — odpięty czujnik).
- **Linie 694–714 (Test 4: Wentylator 30% + STOPPED → RUNNING resume):** Ustawia MANUAL 30%, sprawdza potwierdzenie 30% w `0x500`, wysyła STOP (sprawdza 0% i STATE=3), wysyła START i potwierdza samoczynny powrót wentylatora do 30%!
- **Linie 716–732 (Test 5: Blokada auto-purge przy `MAIN_VALVE`=0):** Zamyka zawór główny, włącza agresywny purge BOTH (2 s / 20 V) i podaje 18 V przez 3,5 s — płytka MUSI wykonać 0 przedmuchów!
- **Linie 734–781 (Test 6: Auto-purge przy `MAIN_VALVE`=1 + blokada <5 V + TIME + blok finally):** Otwiera zawór główny i sprawdza 3 rzeczy: (a) 18 V wyzwala >= 1 purge; (b) 3,0 V (<5 V!) daje dokładnie 0 purge; (c) tryb TIME 2 s wyzwala >= 1 purge. Blok finally ZAWSZE zamyka zawór główny na koniec, nawet po przerwaniu testu!

#### `fccu_tester.py` (linie 783–816): Test 7a i 7b: weryfikacja trwałej pamięci Flash NVS po odłączeniu zasilania

**Kod źródłowy:** `fccu_tester.py` (linie 783–816)

```python
 783 |     def _save_flash_preset(self) -> None:
 784 |         if self.bus is None:
 785 |             messagebox.showwarning("Brak połączenia", "Najpierw połącz się z magistralą CAN.")
 786 |             return
 787 |         self._send_fan_settings(mode=0, p=12, i=2, d=1)
 788 |         time.sleep(0.1)
 789 |         self._send_fan_cmd(1, duty_override=30)
 790 |         time.sleep(0.1)
 791 |         self._send_valve_settings(interval_s=10, duration_ms=100, mode=2, v_thr_mv=20000, cooldown_s=5)
 792 |         self._set_test_status("t7_flash", "ZAPISANO -> ZRESTARTUJ FCCU", "#0055AA")
 793 |         self._set_progress("Odetnij i podłącz zasilanie FCCU (lub wciśnij RESET), potem kliknij 7b.")
 794 |         self._log("[TEST 7a] Zapisano preset w Flash (FAN MANUAL ON 30%, PID 12/2/1, PURGE BOTH 10s/100ms/20V/5s).")
 795 | 
 796 |     def _verify_flash_after_reboot(self) -> None:
 797 |         if self.bus is None:
 798 |             messagebox.showwarning("Brak połączenia", "Najpierw połącz się z magistralą CAN.")
 799 |             return
 800 |         t, _ = self._snapshot()
 801 |         now = time.monotonic()
 802 |         fresh = t["last_rx_500"] is not None and (now - t["last_rx_500"]) < 2.5
 803 |         if fresh and t["state"] == 2 and t["fan_state"] == 1 and t["fan_duty"] == 30 and t["main_valve"] == 0:
 804 |             self._set_test_status("t7_flash", "PASS (RUNNING + FAN 30%)", "green")
 805 |             self._set_progress("Test 7 PASS: FCCU samo przeszło INIT->RUNNING z wentylatorem 30% z Flash.")
 806 |             self._log("[TEST 7b] PASS — po restarcie STATE=RUNNING(2), FAN=ON 30%, MAIN_VALVE=0.")
 807 |         else:
 808 |             self._set_test_status(
 809 |                 "t7_flash",
 810 |                 f"FAIL (ST={t['state']} FAN={t['fan_state']}/{t['fan_duty']}%)",
 811 |                 "red",
 812 |             )
 813 |             self._log(
 814 |                 f"[TEST 7b] FAIL — fresh={fresh}, STATE={t['state']}, FAN={t['fan_state']}/{t['fan_duty']}%, MAIN={t['main_valve']}"
 815 |             )
 816 | 
```

**Co robi ten fragment jako całość:** Dwuetapowy test potwierdzający, że ustawienia zapisane po CAN przetrwają twardy restart płytki.

- **Linie 783–794 (`_save_flash_preset` — krok 7a):** Wysyła do FCCU zestaw nastaw (MANUAL 30%, PID 12/2/1, purge BOTH 10 s / 100 ms / 20 V / 5 s) i prosi użytkownika o odcięcie i ponowne podłączenie zasilania płytki.
- **Linie 796–815 (`_verify_flash_after_reboot` — krok 7b):** Sprawdza po restarcie, czy świeża ramka `0x500` (<2,5 s) melduje STATE=`RUNNING(2)`, FAN=ON 30% oraz bezpiecznie zamknięty `MAIN_VALVE`=0.

#### `fccu_tester.py` (linie 817–903): Odświeżanie GUI 10 Hz (_refresh_ui), obsługa logu i punkt wejścia __main__

**Kod źródłowy:** `fccu_tester.py` (linie 817–903)

```python
 817 |     # ------------------------------------------------------------------
 818 |     # Odświeżanie GUI (10 Hz)
 819 |     # ------------------------------------------------------------------
 820 |     def _refresh_ui(self) -> None:
 821 |         now = time.monotonic()
 822 |         t, hz_507 = self._snapshot()
 823 | 
 824 |         if t["state"] is not None:
 825 |             self.tel_vars["state"].set(STATE_LABELS.get(t["state"], str(t["state"])))
 826 |             m_txt = "OPEN (1)" if t["main_valve"] else "CLOSED (0)"
 827 |             p_txt = "PURGING (1)" if t["purge_valve"] else "CLOSED (0)"
 828 |             self.tel_vars["valves"].set(f"MAIN: {m_txt}  |  PURGE: {p_txt}")
 829 |             self.tel_vars["fan_status"].set(f"{'ON' if t['fan_state'] else 'OFF'}  |  {t['fan_duty']}%")
 830 | 
 831 |         if t["last_purge_ts"] is not None:
 832 |             ago = now - t["last_purge_ts"]
 833 |             self.tel_vars["purge_stats"].set(f"{t['purge_count']} szt. ({ago:.1f} s temu)")
 834 |         else:
 835 |             self.tel_vars["purge_stats"].set(f"{t['purge_count']} szt.")
 836 | 
 837 |         self.tel_vars["h2_total"].set(f"{t['h2_total']:.3f} Ln  (rx: {t['count_506']})")
 838 |         self.tel_vars["h2_flow"].set(f"{t['h2_flow']:.3f} Ln/min")
 839 |         self.tel_vars["hz_507"].set(f"{hz_507:.1f} Hz  (rx: {t['count_507']})")
 840 |         self.tel_vars["flow_press"].set(
 841 |             f"LP {t['h2_lp']:.2f} | HP {t['h2_hp']:.2f} bar | LK {t['leakage_v']:.2f} V"
 842 |         )
 843 |         self.tel_vars["fc_temp"].set(f"{t['fc_temp_c']:.2f} °C")
 844 |         self.tel_vars["bme280"].set(
 845 |             f"{t['amb_temp_c']:.2f} °C | {t['amb_hum']:.1f} % | {t['amb_press']:.1f} hPa"
 846 |         )
 847 |         self.tel_vars["power"].set(
 848 |             f"FC: {t['fc_v']:.2f} V / {t['fc_a']:.2f} A  |  DCDC: {t['dcdc_v']:.2f} V / {t['dcdc_a']:.2f} A"
 849 |         )
 850 | 
 851 |         with self.lock:
 852 |             self.auto_progress_var.set(self.auto_progress_text)
 853 |             for key, (txt, color) in self.test_status.items():
 854 |                 self.test_lbls[key].configure(text=txt, foreground=color)
 855 | 
 856 |         lines = []
 857 |         for _ in range(100):
 858 |             try:
 859 |                 lines.append(self.log_queue.get_nowait())
 860 |             except queue.Empty:
 861 |                 break
 862 | 
 863 |         if lines:
 864 |             self.log_text.configure(state="normal")
 865 |             self.log_text.insert("end", "\n".join(lines) + "\n")
 866 |             line_count = int(self.log_text.index("end-1c").split(".")[0])
 867 |             if line_count > 700:
 868 |                 self.log_text.delete("1.0", f"{line_count - 550}.0")
 869 |             self.log_text.see("end")
 870 |             self.log_text.configure(state="disabled")
 871 | 
 872 |         self.root.after(100, self._refresh_ui)
 873 | 
 874 |     def _log(self, msg: str) -> None:
 875 |         ts = time.strftime("%H:%M:%S")
 876 |         try:
 877 |             self.log_queue.put_nowait(f"[{ts}] {msg}")
 878 |         except queue.Full:
 879 |             pass
 880 | 
 881 |     def _clear_log(self) -> None:
 882 |         self.log_text.configure(state="normal")
 883 |         self.log_text.delete("1.0", "end")
 884 |         self.log_text.configure(state="disabled")
 885 | 
 886 |     def _reset_counters(self) -> None:
 887 |         with self.lock:
 888 |             self.telemetry["count_504"] = 0
 889 |             self.telemetry["count_506"] = 0
 890 |             self.telemetry["count_507"] = 0
 891 |             self.telemetry["purge_count"] = 0
 892 |             self.telemetry["last_purge_ts"] = None
 893 |             self.rx_507_times.clear()
 894 | 
 895 |     def _on_close(self) -> None:
 896 |         self._disconnect()
 897 |         self.root.destroy()
 898 | 
 899 | 
 900 | if __name__ == "__main__":
 901 |     app_root = tk.Tk()
 902 |     FCCUTesterApp(app_root)
 903 |     app_root.mainloop()
```

**Co robi ten fragment jako całość:** Bezpiecznie przenosi dane ze słownika telemetrii i kolejki logów na widżety ekranu w głównym wątku tkinter.

- **Linie 820–872 (`_refresh_ui`):** Co 100 ms pobiera `_snapshot()`, aktualizuje wszystkie 11 wierszy telemetrii, statusy 7 testów oraz dopisuje do 100 oczekujących linii z `log_queue` (przycinając log powyżej 700 linii do 550, żeby pamięć RAM komputera nigdy nie rosła w nieskończoność).
- **Linie 874–903 (`_log`, `_clear_log`, `_reset_counters`, `_on_close`, `__main__`):** Formatuje wpisy logu ze znacznikiem [HH:MM:SS], czyści okno/liczniki, bezpiecznie zamyka magistralę przy wyjściu i uruchamia pętlę zdarzeń `app_root.mainloop`().

---

## Część X. Instrukcja obsługi, mapa CAN, komendy i poradnik edycji kodu

Ta część to Twoja codzienna „ściągawka operatora i programisty”. Znajdziesz tu wszystkie ramki CAN, gotowe komendy do kopiowania w PowerShellu, przepis krok po kroku jak bezpiecznie modyfikować kod w przyszłości oraz tabelę najczęstszych problemów i ich błyskawicznych rozwiązań.

### 10.1. Kompletna mapa ramek CAN (500 kbps, 29-bit Extended ID)

Wszystkie sterowniki w bolidzie korzystają ze wspólnego słownika DBC w repozytorium `lib-can-definitions`. Wszystkie ID poniżej to identyfikatory rozszerzone (29-bit, flaga IDE).

#### Ramki WYSYŁANE przez FCCU (TX)

| Nazwa ramki | ID (Hex) | Rozmiar | Częstotliwość | Zawartość i dokładne skale |
| --- | --- | --- | --- | --- |
| **`FCCU_STATE`** | `0x500` | 2 B | 100 Hz (10 ms) + każda zmiana | Bajt 0: bity 0–3 STATE (0=INIT, 1=STARTING, 2=RUNNING, 3=STOPPED), bit 4 `MAIN_VALVE`, bit 5 `PURGE_VALVE`, bit 6 `FAN_STATE`. Bajt 1: `FAN_DUTY` (0–100%). |
| **`FCCU_HYDROGEN`** | `0x502` | 6 B | 1 Hz (1000 ms) | `H2_LP_PRESSURE` (uint16, skala 0,01 bar), `H2_HP_PRESSURE` (uint16, skala 0,01 bar), `LEAKAGE_VOLTAGE` (int16, skala 0,01 V). |
| **`FCCU_POWER`** | `0x503` | 8 B | 1 Hz (gdy EXTRA_SENSORS=1) | `FC_VOLTAGE` (0,01 V), `FC_CURRENT` (0,01 A), `DCDC_VOLTAGE` (0,01 V), `DCDC_CURRENT` (0,01 A) — wszystkie int16. |
| **`FCCU_ENVIRONMENT`** | `0x504` | 8 B | 1 Hz (NTC lub BME280) | `FC_TEMP_C` (int16, 0,01°C — `GPIO10`), `AMBIENT_TEMP_C` (int16, 0,01°C), `AMBIENT_HUMIDITY` (uint16, 0,01%), `AMBIENT_PRESSURE` (uint16, 0,01 hPa). |
| **`FCCU_HYDROGEN_TOTAL`** | `0x506` | 4 B | 1 Hz (1000 ms) | `H2_TOTAL_VOLUME` (uint32, skala 0,001 Ln — np. 1000 = 1,000 Ln = bajty E8 03 00 00). Sumaryczne zużycie od startu zasilania. |
| **`FCCU_HYDROGEN_FLOW`** | `0x507` | 4 B | 100 Hz (osobny wątek) | `H2_FLOW` (uint32, skala 0,001 Ln/min — np. 12345 = 12,345 Ln/min = bajty 39 30 00 00). Chwilowy przepływ z okresu impulsów. |

#### Ramki ODBIERANE przez FCCU (RX — 7 filtrów sprzętowych)

| Nazwa ramki | ID (Hex) | Rozmiar | Zapis Flash? | Znaczenie i uwagi bezpieczeństwa |
| --- | --- | --- | --- | --- |
| **`FCCU_SYSTEM_ENABLE`** | `0x510` | 1 B | Nie | `CMD_SYSTEM_ENABLE`: 0 = natychmiastowy STOP (chronione flagą atomową!), 1 = START. Resetuje zegar failsafe 3000 ms. |
| **`FCCU_MAIN_VALVE_COMMAND`** | `0x511` | 1 B | Nie | `CMD_MAIN_VALVE`: 0 = zamknij, 1 = otwórz zawór główny wodoru (na zboczu 0->1 zeruje stoper auto-purge). |
| **`FCCU_MANUAL_PURGE`** | `0x512` | 1 B | Nie | `CMD_MANUAL_PURGE`: tylko wartość `TRIGGER_PURGE` (1) wyzwala ręczny przedmuch w stanie RUNNING (0 ignorowane). |
| **`FCCU_FAN`** | `0x513` | 2 B (lub 1 B) | TAK (NVS) | Bajt 0: `CMD_FAN_ON` (0/1), Bajt 1: `CMD_FAN_DUTY` (0–100%). Obsługuje też starą 1-bajtową ramkę (1->100%, 0->0%). |
| **`FCCU_FAN_SETTINGS`** | `0x520` | 8 B | TAK (NVS) | FAN_MODE (0=MANUAL, 1=LINEAR, 2=PID), bajt wyrównania, `P_GAIN`, `I_GAIN`, `D_GAIN` (uint16, 0–1000). |
| **`FCCU_VALVE_SETTINGS`** | `0x521` | 8 B (lub 4 B) | TAK (NVS) | `PURGE_INTERVAL_S` (int16), `PURGE_DURATION_MS` (10–500 ms!), `PURGE_MODE` (0=TIME, 1=VOLTAGE, 2=BOTH), `THRESHOLD_MV`, `COOLDOWN_S`. Stara ramka 4 B zachowuje ustawienia napięciowe. |
| **`MCU_ANALOG_FUEL_CELL`** | `0x104` | 8 B | Nie | Wysyłana przez MCU. Pole `FUEL_CELL_OUTPUT_VOLTAGE` ma skalę 0,002 V → w `fccu_can.c` ZAWSZE mnożone x2! Ważne przez 2000 ms. |

### 10.2. Wszystkie przydatne komendy (PowerShell / West / QEMU / Git / Python)

> [!TIP]
> **Krok 0: Aktywacja środowiska Python (.venv) przed użyciem west**
>
> Za każdym razem, gdy otwierasz nowe okno PowerShella, aktywuj wirtualne środowisko Zephyra:
>
> ```powershell
> C:\HydroGreen\zephyr-hydrogreen-workspace\.venv\Scripts\Activate.ps1
> ```

| Co chcesz zrobić? | Dokładna komenda w PowerShellu | Co dokładnie robi? |
| --- | --- | --- |
| **Zbudować czysty firmware na płytkę `fccu_v2`** | `cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka`<br>`west build -p always` | Kasuje stary katalog build (-p always = pristine), sprawdza Devicetree i Kconfig, kompiluje wszystkie 13 plików `.c` z `-Wall -Wextra -Werror` i tworzy `zephyr.elf` / `zephyr.bin`. |
| **Szybko przebudować po drobnej edycji `.c`** | `west build` | Kompiluje tylko zmienione pliki — zajmuje 1–2 sekundy zamiast kilkunastu. |
| **Wgrać firmware na płytkę po USB** | `west flash` | Uruchamia esptool z `board.cmake` i wgrywa zbudowany obraz do pamięci Flash ESP32-S3. |
| **Uruchomić wszystkie 62 testy bez płytki (QEMU)** | `cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka\tests`<br>`west build -p always -b qemu_cortex_m3 -t run` | Kompiluje testy z prawdziwymi modułami core/ i comm/ i uruchamia wszystkie 8 zestawów (62 testy) w wbudowanym symulatorze QEMU. Oczekiwany wynik: PROJECT EXECUTION SUCCESSFUL. |
| **Uruchomić wszystkie 62 testy na fizycznej płytce** | `cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka\tests`<br>`west build -p always -b fccu_v2/esp32s3/procpu`<br>`west flash` | Wgrywa aplikację testową na ESP32-S3 — wyniki 62 testów pojawią się w konsoli szeregowej (KiTTY / PuTTY) po resecie płytki. |
| **Naprawić konflikt wersji Ninja (CLion vs PowerShell)** | `Remove-Item -Recurse -Force build`<br>`west build -p always` | Usuwa zablokowany plik .`ninja_log` po przełączeniu między CLionem a PowerShellem i buduje od zera. |
| **Uruchomić graficzny tester CAN (PCAN-USB)** | `python fccu_tester.py` | Otwiera okno aplikacji stanowiskowej PC (wymaga zainstalowanego pakietu python-can: `pip install python-can`). |
| **Obejrzeć logi z płytki w KiTTY / PuTTY** | `Port: COMx (USB Serial Device), Prędkość: 115200 bps, 8N1` | Wyświetla na żywo wszystkie komunikaty `LOG_INF`, `LOG_WRN` i `LOG_ERR` z ESP32-S3 prosto po kablu USB-C. |
| **Sprawdzić zmienione pliki i zapisać w Git** | `git status`<br>`git add .`<br>`git commit -m "Opis zmiany"`<br>`git push` | Pokazuje zmodyfikowane pliki, pakuje je w commit z opisem i wysyła na GitHuba. (Upewnij się, że foldery `build/` i `tests/build`/ są w .gitignore!). |

#### Szybka ściągawka do skopiowania jednym kliknięciem (PowerShell)

```powershell
# 0. Aktywacja środowiska Zephyr (.venv)
C:\HydroGreen\zephyr-hydrogreen-workspace\.venv\Scripts\Activate.ps1

# 1. Czysta kompilacja i wgranie firmware na płytkę fccu_v2 (ESP32-S3)
cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka
west build -p always
west flash

# 2. Uruchomienie wszystkich 62 testów automatycznych bez płytki (QEMU)
cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka\tests
west build -p always -b qemu_cortex_m3 -t run

# 3. Uruchomienie stanowiskowego testera CAN (PCAN-USB @ 500 kbps)
cd C:\HydroGreen\zephyr-hydrogreen-workspace\Inzynierka
python fccu_tester.py
```

### 10.3. Poradnik przyszłego opiekuna: „Jak bezpiecznie zmienić X w tym kodzie?”

Gdy za rok przyjdzie nowa osoba i będzie chciała dostosować FCCU do nowego ogniwa, czujnika albo regulaminu — oto gotowe przepisy krok po kroku:

#### Przepis 1: Zmiana progu temperatury, czasu failsafe, parametrów NTC albo włączenie dodatkowych ADC

- **Krok 1:** Otwórz WYŁĄCZNIE plik `src/fccu_config.h.`
- **Krok 2:** Zmień wybraną stałą (np. `FCCU_FAN_LINEAR_ON_TEMP_C`, `FCCU_FAN_PID_SETPOINT_C`, `FCCU_CAN_TIMEOUT_MS`, `FCCU_USE_EXTRA_SENSORS` z 0 na 1, `FCCU_FC_TEMP_NTC_BETA_K` dla nowego termistora, albo `FCCU_AUTO_START_FROM_INIT` na 0, gdy dodacie fizyczną stacyjkę / wymóg startu z MCU).
- **Krok 3:** Uruchom 62 testy w `tests/` (`west build -p always -b qemu_cortex_m3 -t run`) — jeśli zmieniłeś progi testowane w asercjach, sprawdź czy wszystko jest spójne, a potem zbuduj i wgraj główny firmware (`west build -p always` && `west flash`).

#### Przepis 2: Zmiana fizycznego pinu GPIO na nowej wersji płytki PCB (np. fccu_v3)

- **Krok 1:** NIE ruszaj żadnego pliku `.c`! Otwórz `boards/espressif/fccu_v2/fccu_v2_procpu.dts` (dla zwykłych pinów GPIO, przycisków, ADC, okresów PWM) oraz `boards/espressif/fccu_v2/fccu_v2-pinctrl.dtsi` (dla pinów magistral CAN, I2C, UART, LEDC).
- **Krok 2:** Pamiętaj o numeracji banków GPIO w ESP32-S3: `GPIO0`..`GPIO31` to `&gpio0` `<numer>`, a `GPIO32`..`GPIO48` to `&gpio1` `<numer - 32>` (np. `GPIO46` = `&gpio1 14`, `GPIO45` = `&gpio1 13`, `GPIO36` = `&gpio1 4`).
- **Krok 3:** Zrób czyste budowanie '`west build -p always`' (przebuduje Devicetree) i wgraj na płytkę.

#### Przepis 3: Dodanie zupełnie nowej ramki CAN (odbieranej lub wysyłanej)

- **Krok 1:** Najpierw dodaj definicję ramki do wspólnego pliku `.dbc` w repozytorium `lib-can-definitions` i wygeneruj nowe `candef.h` / `candef.c`.
- **Krok 2 (TX):** Jeśli ramka jest WYSYŁANA: dopisz brakujące pole do struktury `fccu_telemetry_t` w `src/comm/fccu_can.h`, wypełnij je w `fccu_controller_tick()` w `src/core/fccu_controller.c` i dodaj blok `candef_*_pack`() + `can_send()` w `src/comm/fccu_can.c.`
- **Krok 2 (RX):** Jeśli ramka jest ODBIERANA: dopisz ID do tablicy `rx_ids`[] w `fccu_can_init()`, dodaj gałąź case w `can_rx_callback()`, dopisz nowy typ zdarzenia w `src/fccu_events.h` i obsłuż go w `switch` w `fccu_controller_handle_event()`.
- **Krok 3:** Dopisz test w `tests/src/test_fccu_can.c` oraz `tests/src/test_fccu_control_loop.c` i upewnij się, że 100% testów przechodzi w QEMU!

#### Przepis 4: Dodanie nowego pliku `.c` do projektu

- **Krok 1:** Utwórz parę `plik.h` + `plik.c` w odpowiednim folderze (core/ dla czystej logiki, bsp/ dla sprzętu, comm/ dla komunikacji).
- **Krok 2:** Dopisuj nowy plik `.c` do `target_sources(...)` w głównym `CMakeLists.txt` (a jeśli to moduł logiki/komunikacji, również do `tests/CMakeLists.txt`) i napisz do niego nowy plik `tests/src/test_`*`.c`.

### 10.4. Diagnostyka najczęstszych problemów (Tabela „Objaw -> Przyczyna -> Rozwiązanie”)

| Objaw | Najczęstsza przyczyna | Jak naprawić w 1 minutę? |
| --- | --- | --- |
| **Dioda na płytce mruga 2x szybko co sekundę (`STATUS_CAN_ERROR`)** | Brak innego aktywnego urządzenia na CAN (brak bitu ACK), odpięte przewody CAN-H/CAN-L, brak terminatora 120 Ω albo zły bitrate. | Sprawdź rezystory 120 Ω na końcach magistrali, zamianę CAN-H/L i upewnij się, że podłączony PCAN / MCU pracuje na 500 kbps. |
| **Wentylator sam wchodzi na 100% mimo zimnego ogniwa** | Odpięty, przerwany lub uszkodzony termistor NTC na `GPIO10` (napięcie >= 3070 mV → `fc_temp_valid` == `false` → celowy fail-safe 100%!). | Sprawdź log w KiTTY ('FC temp invalid (adc=... mV)') oraz wtyczkę J7 termistora. Na testy bez czujnika przełącz wentylator na tryb MANUAL (`0x520`). |
| **System sam przechodzi do STOPPED po 3 sekundach** | Działa zabezpieczenie `FCCU_ENABLE_CAN_FAILSAFE` (3000 ms bez żadnej komendy CAN od mastera). | W bolidzie MCU musi wysyłać keepalive (np. `0x510`=1) częściej niż co 3 s. Na testy biurkowe bez mastera ustaw tymczasowo `FCCU_ENABLE_CAN_FAILSAFE` 0. |
| **Auto-purge nie strzela mimo niskiego napięcia lub upływu czasu** | Zamknięty zawór główny (`MAIN_VALVE`=0), napięcie z `0x104` < 5 V (blokada wyłączonego ogniwa) lub ramka `0x104` starsza niż 2 s. | Otwórz zawór główny (`0x511`=1) i nadawaj `0x104` co 100 ms z napięciem w przedziale 5,0 V .. próg. |
| **Błąd 'ninja: build log version is too new / Permission denied'** | Zderzenie nowszego ninja z PowerShella ze starszym ninja wbudowanym w CLion w tym samym folderze `build/`. | Usuń folder build (`Remove-Item -Recurse -Force build`) i uruchom `west build -p always.` |
| **Błąd 'undefined reference to ...' przy linkowaniu** | Nowy plik `.c` nie został dopisany do `target_sources()` w `CMakeLists.txt` albo nie zapisano pliku (Ctrl+S). | Zapisz wszystkie pliki i dodaj ścieżkę pliku `.c` w `CMakeLists.txt` (i w `tests/CMakeLists.txt` dla testów). |
| **Błąd kompilacji pod `-Werror` (np. unused parameter / sign-compare)** | Rygorystyczna flaga `-Werror` zamienia ostrzeżenie C w błąd. | Użyj `ARG_UNUSED(x)` dla nieużywanych parametrów i dodaj przyrostki U/ULL dla liczb bez znaku — NIE wyłączaj `-Werror`! |

---

## Część XI. Wielki słowniczek pojęć (A–Z) — bez technicznego żargonu

Szybka ściągawka każdego terminu i skrótu, jaki pojawił się w projekcie FCCU v2:

| Termin / Skrót | Proste wyjaśnienie po ludzku |
| --- | --- |
| **ACK (CAN Acknowledge)** | Sprzętowy bit potwierdzenia wysyłany automatycznie przez inne urządzenie na magistrali CAN, gdy ramka dotarła bez zakłóceń. |
| **ADC** | Przetwornik analogowo-cyfrowy — wbudowany woltomierz zamieniający napięcie czujnika (mV) na liczbę w programie. |
| **ADS1015** | Zewnętrzny, dokładny 4-kanałowy przetwornik ADC wlutowany na płytce `fccu_v2` na magistrali `I2C0` (adres `0x48`). |
| **Anti-Idiot** | Ochrona przed wpisaniem niebezpiecznych nastaw (u nas: czas otwarcia zaworu purge musi mieścić się między 10 a 500 ms). |
| **Anti-windup** | Zabezpieczenie w regulatorze PID powstrzymujące narastanie sumy błędów (całki I), gdy wentylator już osiągnął 100% mocy. |
| **Asercja (`zassert_*`)** | Sprawdzenie warunku w teście automatycznym: jeśli warunek nie jest spełniony, test natychmiast kończy się porażką (FAIL). |
| **`atomic_t`** | Zmienna modyfikowana jednym niepodzielnym ruchem procesora — bezpieczna między wątkami i przerwaniami. |
| **BME280 / BMP280** | Czujnik temperatury, ciśnienia (i wilgotności w BME) otoczenia podpinany na `I2C0` pod adresem `0x76` lub `0x77`. |
| **BSP** | Board Support Package — warstwa kodu (`src/bsp`/) rozmawiająca bezpośrednio ze sprzętem płytki. |
| **`BUS_OFF`** | Stan awaryjny kontrolera CAN po zbyt wielu błędach na linii (np. zwarcie przewodów); nasz kod próbuje go podnieść przez `can_recover()`. |
| **CAN / TWAI** | Samochodowa sieć dwuprzewodowa łącząca sterowniki pojazdu (500 kbps); w ESP32-S3 kontroler CAN nosi nazwę TWAI. |
| **CMake / Ninja / West** | Zestaw narzędzi budujących program: west steruje wszystkim, CMake generuje plan kompilacji, a Ninja bardzo szybko kompiluje pliki. |
| **`const`** | Słowo kluczowe w C: zmienna tylko do odczytu (zakaz modyfikacji). |
| **Cooldown** | Minimalny czas przerwy [s] między kolejnymi przedmuchami wywołanymi spadkiem napięcia ogniwa. |
| **DBC / `candef.h`** | Plik opisujący strukturę bajtów wszystkich ramek CAN w zespole; na jego podstawie generowany jest kod `candef.h` / `candef.c`. |
| **Debounce** | Eliminacja drgań styków przycisku (25 ms) lub zakłóceń przepływomierza (1000 us), by jedno kliknięcie nie liczyło się jako pięć. |
| **Devicetree (`.dts` / `.dtsi`)** | Pliki opisujące mapę elektroniki płytki (piny, adresy I2C, kanały ADC, prędkość CAN) czytane przez Zephyra podczas kompilacji. |
| **Duty cycle (wypełnienie)** | Procent czasu (0–100%), przez jaki sygnał PWM jest włączony — bezpośrednio określa moc wentylatora. |
| **Extended ID (IDE)** | Rozszerzony 29-bitowy format numerów ramek CAN używany w naszym bolidzie. |
| **Fail-safe** | Zasada bezpieczeństwa: w razie awarii system sam przechodzi w najbezpieczniejszy stan (zamknięcie zaworów / 100% chłodzenia). |
| **FCCU** | Fuel Cell Control Unit — nasz sterownik ogniwa paliwowego. |
| **Flash / NVS** | Pamięć nieulotna zachowująca program i zapisane ustawienia po odłączeniu zasilania (NVS = system plików klucz-wartość). |
| **GPIO** | Uniwersalna nóżka wejścia/wyjścia procesora (0 V lub 3,3 V). |
| **HAL / Mock (Atrapa)** | Warstwa abstrakcji sprzętu (tablica wskaźników na funkcje). Pozwala podmienić w testach prawdziwy sprzęt na lekkie atrapy (mocki). |
| **Histereza** | Dwa różne progi włączania (35°C) i wyłączania (30°C) zapobiegające ciągłemu kłapaniu wentylatora na granicy jednej temperatury. |
| **I2C (SDA / SCL)** | Dwuprzewodowa magistrala komunikacji z czujnikami na płytce (SDA=`GPIO35`, SCL=`GPIO34`). |
| **ISR (Przerwanie)** | Błyskawiczna funkcja wywoływana przez sprzęt w momencie pojawienia się impulsu, kliknięcia lub ramki CAN. |
| **Kconfig / `prj.conf`** | System przełączników włączających lub wyłączających poszczególne sterowniki i funkcje Zephyra. |
| **`k_msgq`** | Bezpieczna kolejka FIFO w Zephyrze przekazująca zdarzenia (`fccu_event_t`) z przerwań do pętli głównej. |
| **`k_work_delayable`** | Nieblokujący budzik Zephyra zlecający wykonanie funkcji za X milisekund bez zatrzymywania procesora. |
| **Little-endian** | Kolejność zapisu wielobajtowych liczb od najmniej znaczącego bajtu (np. 1000 = `0x03E8` zapisane jako E8 03 00 00). |
| **Maszyna stanów** | Porządkowanie pracy programu w sztywne tryby (INIT, STARTING, RUNNING, STOPPED) z jasnymi zasadami przejść. |
| **MCU / SWU / TCU** | Pozostałe komputery w pojeździe: MCU = komputer główny napędu, SWU = kierownica, TCU = telemetria. |
| **NTC** | Termistor, którego rezystancja maleje wraz ze wzrostem temperatury. |
| **PID** | Regulator wyliczający płynną moc wentylatora z sumy trzech składników: proporcjonalnego (P), całkującego (I) i różniczkującego (D). |
| **Purge (przedmuch)** | Krótkie otwarcie zaworu wylotowego ogniwa (10–500 ms) w celu usunięcia nagromadzonej wody i azotu. |
| **PWM / LEDC** | Szybkie pulsowanie zasilaniem (25 kHz) pozwalające płynnie sterować obrotami wentylatora; w ESP32-S3 generuje je moduł LEDC. |
| **QEMU** | Wbudowany w Zephyr SDK symulator procesora pozwalający uruchamiać nasze 62 testy na komputerze bez podłączania płytki. |
| **`static`** | Słowo w C ograniczające widoczność zmiennej lub funkcji wyłącznie do jednego pliku `.c`. |
| **`volatile`** | Słowo w C nakazujące procesorowi za każdym razem czytać świeżą wartość zmiennej prosto z pamięci RAM (ważne przy wielowątkowości). |
| **Watchdog (WDT)** | Sprzętowy zegar (2000 ms) resetujący procesor, jeśli program się zawiesi. |
| **Wraparound** | Przekręcenie licznika `uint32_t` z powrotem na 0 po osiągnięciu maksimum (~49,7 dnia). Odejmowanie (now - start) jest na to w 100% odporne. |
| **ztest** | Oficjalny framework testów jednostkowych w Zephyr RTOS. |
