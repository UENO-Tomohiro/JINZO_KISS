# JINZO KISS version 0.02

**JINZO KISS** is a KISekae Set system (KISS) viewer for **Windows CE** (Handheld PC / Palm-size PC), created by the author of **[xkiss](https://github.com/UENO-Tomohiro/xkiss)**.  
**JINZO KISS** は、**Windows CE**向けの着せ替えセットシステム（KISS）ビューアです。

---

## Author / 作者
* **Tomohiro Ueno / 上野 智弘**

---

## Origin of the Name "JINZO" / 「JINZO」という名前の由来
The prefix "JINZO" derives from the Japanese word for **kidney** (*jinzō* / 腎臓) rather than artificial.  
シリーズ共通の冠「JINZO」は、「人造」ではなく内臓の「腎臓」に由来しています。

---

## Features & Technical Highlights / 主な特徴と技術的工夫
* **KISS/GS2 Specification Support**: Supports `KISS GS2.24` standards for Windows CE.
* **Supported Architectures**: HP Jornada 680 (SH3) and CASIO Cassiopeia E-55 (MIPS).

---

## Repository Contents / ファイル構成
* `src/` — Complete C/Win32 source code and resource files for *JINZO KISS* ver. 0.02
* `bin/` — Original prebuilt distribution archives for **MIPS** and **SH3** processors

---

## Usage / 実行方法
1. Place `kiss.exe` from the appropriate `bin/` archive onto your Windows CE device.
2. Launch `KISS.exe` and select the `.cnf` file to start.

---

## Original Archive Page / オリジナル公開ページ
* [JINZO COLLECTION - おまけコーナー](http://www.tomozon.sakura.ne.jp/wince/JINZO_COLLECTION/DATA_BOOK/omake.html)

---

## Development Story / 開発エピソード
* **Origin of "JINZO"**: Named after the author's chronic kidney stones (*jinzō* / 腎臓) during the creation of *JINZO Paint* (whose icon depicts a glowing stone inside a kidney).  
  「JINZO」は持病の**腎臓結石**に由来し、『JINZO Paint』のアイコンも腎臓の中で結石が光るデザインになっています。
* **Early Windows CE Struggles**: Built on top of the *JINZO Paint* codebase after overcoming Win32 API learning curves and x86 emulator discrepancies via direct debugging on MIPS/SH3 hardware (CASIO Cassiopeia E-55 & HP Jornada 680).  
  『JINZO Paint』の土台を流用して開発。エミュレータと実機の挙動差やWin32 APIの調査に苦労しつつ、実機デバッグで仕上げました。

## Links / 関連リンク
* **xkiss (1993 X Window System version)**: https://github.com/UENO-Tomohiro/xkiss
* **Original Archive Page**: http://www.tomozon.sakura.ne.jp/wince/JINZO_COLLECTION/DATA_BOOK/omake.html


---

## Disclaimer / 注意事項
* Archived as-is from the original distribution for historical preservation and retrocomputing enthusiasts.
