# AmbiX12

**AmbiX12** is a lightweight native C++ plugin for **X-Plane 12 (12.4.4+)** designed to fine-tune atmospheric scattering, clouds, lighting, post-processing, sound volume levels, and simulator environment settings in real time via a clean ImGui interface.

**AmbiX12** — гэта лёгкі натыўны C++ плагін для **X-Plane 12 (12.4.4+)**, прызначаны для тонкай налады рассейвання атмасферы, аблокаў, асвятлення, посткаларыстыкі, узроўняў гуку і параметраў навакольнага асяроддзя сімулятара ў рэжыме рэальнага часу праз зручны інтэрфейс ImGui.

---

## 🇬🇧 English

### Features
* **Clouds & Atmosphere:** Real-time control over atmospheric scattering, sun glare, cloud density, direct lighting, high/low frequency noise ratios, and 3D rain/snow toggle.
* **Color & Lights:** Ozone scattering (RGB) adjustment, autoexposure gain, far lights boost, night city lights brightness, SDR brightness/saturation gain, and dynamic altitude-based photometric star brightness (MSL + AGL).
* **Sound Volume Mixer:** Cockpit-style rotary knobs with visual level bars for Master, Aircraft Exterior/Interior, Pilot, Copilot, Radios, Environmental, and UI volumes.
* **Misc Settings & Altimeter:** One-click **SET QNH** / **STD** synchronization for all altimeters, Airport Lights override (`AUTO` / `ON` / `OFF`) and brightness level, Road Traffic toggle & visibility distance, Static Aircraft density (`OFF` / `LOW` / `MID` / `HI`), Bloom exponent, LOD bias, and real system time toggle.
* **Preset Management:** Instant **SAVE**, **RELOAD**, and **DEFAULT** settings stored in `AmbiX12_settings.cfg`.
* **Cross-Platform Native Binary:** Supports **Windows (x64)**, **macOS (Universal Intel & Apple Silicon)**, and **Linux (x64)** with no external Lua dependencies required.

### Installation
1. Download the latest `AmbiX12_v*.zip` archive from the [Releases](https://github.com/DedYulya/AmbiX12_CPP/releases) page.
2. Extract the `AmbiX12` folder into your `X-Plane 12/Resources/plugins/` directory.
   * Resulting path: `X-Plane 12/Resources/plugins/AmbiX12/64/win.xpl` (or `mac.xpl` / `lin.xpl`).
3. Launch X-Plane 12.

### Usage
* **Top Menu:** Open via `Plugins -> AmbiX12 -> Open Settings`.
* **Keybind / Joystick Command:** Bind `DedYulya/AmbiX12/popup` in X-Plane Keyboard or Joystick settings to toggle the window.
* **Controls Tips:**
  * Scroll the mouse wheel over any slider or rotary knob for fine adjustment (`Shift` + wheel for ultra-fine, `Ctrl` + wheel for fast step).
  * Click the reset button next to any slider (or double-click a volume knob) to restore its default value.

---

## 🇧🇾 Беларуская

### Магчымасці
* **Аблокі і атмасфера (Clouds & Atmo):** Налада атмасфернага рассейвання, сонечных блікаў, шчыльнасці аблокаў, прамога асвятлення, высока- і нізкачашчынных шумоў, а таксама адключэнне 3D-дажджу/снегу.
* **Колер і асвятленне (Color & Lights):** Рэгуляванне азонавага рассейвання (RGB), аўтаэкспазіцыі, далёкіх агнёў, яркасці начных гарадоў, агульнай яркасці/насычанасці SDR, а таксама дынамічная яркасць зорак у залежнасці ад вышыні палёту (MSL і AGL).
* **Мікшар гуку (Sound Volume):** Зручныя паваротныя ручкі з зялёнымі індыкатарамі ўзроўню для агульнай гучнасці, знешніх і ўнутраных гукаў самалёта, пілота, другога пілота, радыёсувязі, навакольнага асяроддзя і інтэрфейсу.
* **Іншыя налады і вышынямер (Misc Settings):** Сінхранізацыя ціску **SET QNH** і **STD** адным націскам на ўсіх вышынямерах, кіраванне агнямі аэрапорта (`AUTO` / `ON` / `OFF`) і іх яркасцю, уключэнне і далёкасць бачнасці дарожнага трафіку, шчыльнасць статычных самалётаў (`OFF` / `LOW` / `MID` / `HI`), экспанента Bloom, LOD Bias і сінхранізацыя з рэальным сістэмным часам.
* **Кіраванне наладамі:** Імгненнае захаванне (**SAVE**), перазагрузка (**RELOAD**) і скід (**DEFAULT**) у файл `AmbiX12_settings.cfg`.
* **Кросплатформавасць:** Натыўная падтрымка **Windows (x64)**, **macOS (Universal Intel і Apple Silicon)** і **Linux (x64)** без неабходнасці ўсталёўваць FlyWithLua або SASL.

### Усталёўка
1. Спампуйце апошні архіў `AmbiX12_v*.zip` са старонкі [Releases](https://github.com/DedYulya/AmbiX12_CPP/releases).
2. Распакуйце папку `AmbiX12` у дырэкторыю `X-Plane 12/Resources/plugins/`.
   * Выніковы шлях: `X-Plane 12/Resources/plugins/AmbiX12/64/win.xpl` (або `mac.xpl` / `lin.xpl`).
3. Запусціце X-Plane 12.

### Выкарыстанне
* **Верхняе меню:** Адкрыйце праз `Plugins -> AmbiX12 -> Open Settings`.
* **Гарачая клавіша / кнопка джойсціка:** Прызначце каманду `DedYulya/AmbiX12/popup` у наладах клавіятуры або джойсціка X-Plane для хуткага адкрыцця і закрыцця акна.
* **Парады па кіраванні:**
  * Круціце кола мышкі над любым паўзунком або ручкай для дакладнай налады (`Shift` + кола — яшчэ больш плаўна, `Ctrl` + кола — хуткі крок).
  * Націсніце кнопку скіду побач з паўзунком (або двойчы пстрыкніце па ручцы гучнасці), каб вярнуць значэнне па змаўчанні.

---

## License
Copyleft 2017–2026 Vital Dziadziula. Distributed under the terms of the **GNU General Public License v3.0**.
