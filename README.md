# react-native-swisseph

Synchronous Swiss Ephemeris **2.09.03** bindings for React Native, implemented
in C/C++ and exposed through JSI.

| | |
| --- | --- |
| React Native | New Architecture, 0.76+ |
| Swiss Ephemeris | 2.09.03 |
| Platforms | iOS, Android and HarmonyOS |
| API | 96 public `swe*` functions |
| License | MIT for this binding; see [License](#license) |

- Synchronous JSI methods, no bridge message per calculation
- TypeScript declarations and all Swiss Ephemeris constants included
- Ships the `.se1` files and `sefstars.txt` needed by the supported calculations

> The repository target is **0.3.x** (SE 2.09.03). The latest npm release is
> 0.2.3 (SE 2.03); see [Versioning](#versioning) for the numeric differences.

## Requirements

- React Native with the New Architecture enabled (0.76+ recommended)
- iOS: CocoaPods
- Android: autolinking + CMake (the C sources are built by the library)
- HarmonyOS: the matching HAR / RNOH project

The old architecture is **not** implemented by 0.1.x or later. If you must use the
old bridge, use `react-native-swisseph@0.0.20`.

All methods are synchronous. Long calculation loops block the JavaScript thread,
so split large jobs into smaller batches and yield between batches when needed.

## Installation

```bash
yarn add react-native-swisseph@0.2.3
# 0.3.x is the repository target and is not published yet.
# For local development, install from the repository/tarball instead.
```

iOS:

```bash
cd ios && pod install
```

Android uses autolinking and CMake. HarmonyOS consumes the matching HAR/RNOH
module instead of React Native autolinking; see [HarmonyOS](#harmonyos). No
manual native method registration is required for the New Architecture.

## Quick start

```ts
import {
  sweCalcUt,
  sweHouses,
  sweJulday,
  Swisseph,
} from 'react-native-swisseph';

const jdUt = sweJulday(2026, 11, 23, 3.833333333, Swisseph.SE_GREG_CAL);

const moon = sweCalcUt(
  jdUt,
  Swisseph.SE_MOON,
  Swisseph.SEFLG_SWIEPH | Swisseph.SEFLG_SPEED,
);
// {longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed}

const houses = sweHouses(
  jdUt,
  Swisseph.SEFLG_SWIEPH,
  39.9042, // geolat
  116.4074, // geolon
  'P', // Placidus
);
// {cusp: number[13], ascmc: number[10]}
```

The constants (`SE_MOON`, `SEFLG_SWIEPH`, `SE_GREG_CAL`, house systems, etc.) are
exported through `Swisseph`; see `src/Swisseph.ts` for the complete list.

## API

All methods are synchronous. Returned cusps use the Swiss Ephemeris convention:
`cusp[0]` is a placeholder, `cusp[1..12]` are the twelve houses. `sweHousePos`
returns a fractional position; the twelfth house can be just below 13.

| Method | Arguments | Returns |
| --- | --- | --- |
| `sweJulday` | `year, month, day, hour, gregflag` | Julian day |
| `sweDeltat` | `tjd` | ΔT in days |
| `sweRevjul` | `julday, gregflag` | `{year, month, day, hour}` |
| `sweUtcTimeZone` | `year, month, day, hour, min, sec, timezone` | `{year, month, day, hour, minute, second}` |
| `sweUtcToJd` | `year, month, day, hour, min, sec, gregflag` | `{tjdEt, tjdUt}` |
| `sweJdetToUtc` | `tjdEt, gregflag` | `{year, month, day, hour, minute, second}` |
| `sweJdut1ToUtc` | `tjdUt, gregflag` | `{year, month, day, hour, minute, second}` |
| `sweSetTopo` | `geolon, geolat, altitude` | `void` |
| `sweGetPlanetName` | `ipl` | planet name |
| `sweCalcUt` | `tjdUt, ipl, iflag` | position + speeds |
| `sweCalc` | `tjdEt, ipl, iflag` | position + speeds |
| `sweCotrans` | `longitude, latitude, distance, eps` | ecliptic/equatorial coordinates |
| `sweHouses` | `tjdUt, iflag, geolat, geolon, hsys` | `{cusp, ascmc}` |
| `sweHousesArmc` | `armc, geolat, eps, hsys` | `{cusp, ascmc}` |
| `sweHousePos` | `armc, geolat, eps, hsys, longitude, latitude` | fractional house position (normally 1..12) |
| `sweSetSidMode` | `sidMode, t0, ayanT0` | `void` |
| `sweGetAyanamsaUt` | `tjdUt` | ayanamsa (UT) |
| `sweGetAyanamsa` | `tjdEt` | ayanamsa (ET) |
| `sweSidtime` | `tjdUt` | sidereal time |
| `sweFixstar` | `star, tjdEt, iflag` | fixed-star position |
| `sweFixstarUt` | `star, tjdUt, iflag` | fixed-star position |
| `sweNodApsUt` | `tjdUt, ipl, iflag, method` | node/perihelion/aphelion vectors |
| `sweHousesEx` | `tjdUt, iflag, geolat, geolon, hsys` | `{cusp, ascmc}` (explicit sidereal flags) |
| `sweHousesEx2` | `tjdUt, iflag, geolat, geolon, hsys` | `{cusp, ascmc, cuspSpeed, ascmcSpeed}` |
| `sweHousesArmcEx2` | `armc, geolat, eps, hsys` | `{cusp, ascmc, cuspSpeed, ascmcSpeed}` |
| `sweGetAyanamsaEx` | `tjdEt, iflag` | ayanamsa from ET |
| `sweGetAyanamsaExUt` | `tjdUt, iflag` | ayanamsa from UT |
| `sweGetAyanamsaName` | `sidMode` | ayanamsa name |
| `sweFixstar2` | `star, tjdEt, iflag` | fixed-star position (SE 2.x API) |
| `sweFixstar2Ut` | `star, tjdUt, iflag` | fixed-star position (SE 2.x API) |
| `sweFixstar2Mag` | `star` | fixed-star magnitude |
| `swePheno` | `tjdEt, ipl, iflag` | `number[20]` phase attributes |
| `swePhenoUt` | `tjdUt, ipl, iflag` | `number[20]` phase attributes |
| `sweAzalt` | `tjdUt, calcFlag, geopos, atpress, attemp, xin` | `[azimuth, trueAlt, apparentAlt]` |
| `sweAzaltRev` | `tjdUt, calcFlag, geopos, xin` | `[longitude, latitude, distance]` |
| `sweRiseTrans` | `tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp` | `{tret, retflag}` |
| `sweRiseTransTrueHor` | same + `horhgt` | `{tret, retflag}` |
| `sweHouseName` | `hsys` (char code, e.g. `80` = `'P'`) | house-system name |
| `sweDateConversion` | `year, month, day, hour, calType` | Julian day |
| `sweTimeEqu` | `tjdUt` | equation of time in days |
| `sweVersion` | — | Swiss Ephemeris version |
| `sweGetLibraryPath` | — | loaded library path |
| `sweClose` | — | `void` |
| `sweSetEphePath` | `path` | `void` |
| `sweSetJplFile` | `fname` | `void` |
| `sweSetInterpolateNut` | `doInterpolate` | `void` |
| `sweSetTidAcc` | `tacc` | `void` |
| `sweGetTidAcc` | — | tidal acceleration |
| `sweSetDeltaTUserdef` | `dt` | `void` |
| `sweSetLapseRate` | `lapseRate` | `void` |
| `sweSetAstroModels` | `samod, iflag` | `void` |
| `sweGetAstroModels` | `samod, iflag` | model detail text |
| `sweFixstarMag` | `star` | fixed-star magnitude |
| `sweNodAps` | `tjdEt, ipl, iflag, method` | `{ascending, descending, perihelion, aphelion}` |
| `sweGauquelinSector` | `tUt, ipl, starname, iflag, imeth, geopos, atpress, attemp` | Gauquelin sector |
| `sweSolEclipseWhere` | `tjdUt, ifl` | `{retflag, geopos, attr, error?}` |
| `sweLunOccultWhere` | `tjdUt, ipl, starname, ifl` | `{retflag, geopos, attr, error?}` |
| `sweSolEclipseHow` | `tjdUt, ifl, geopos` | `{retflag, attr, error?}` |
| `sweSolEclipseWhenLoc` | `tjdStart, ifl, geopos, backward` | `{retflag, tret, attr, error?}` |
| `sweLunOccultWhenLoc` | `tjdStart, ipl, starname, ifl, geopos, backward` | `{retflag, tret, attr, error?}` |
| `sweSolEclipseWhenGlob` | `tjdStart, ifl, ifltype, backward` | `{retflag, tret, error?}` |
| `sweLunOccultWhenGlob` | `tjdStart, ipl, starname, ifl, ifltype, backward` | `{retflag, tret, error?}` |
| `sweLunEclipseHow` | `tjdUt, ifl, geopos` | `{retflag, attr, error?}` |
| `sweLunEclipseWhen` | `tjdStart, ifl, ifltype, backward` | `{retflag, tret, error?}` |
| `sweLunEclipseWhenLoc` | `tjdStart, ifl, geopos, backward` | `{retflag, tret, attr, error?}` |
| `sweGetOrbitalElements` | `tjdEt, ipl, iflag` | 17 named orbital elements |
| `sweOrbitMaxMinTrueDistance` | `tjdEt, ipl, iflag` | `{maxDistance, minDistance, trueDistance}` |
| `sweHeliacalAngle` | `tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, aziSun, aziMoon, altMoon` | `[heliacalAngle, arcusVisionis, ...]` |
| `sweTopoArcusVisionis` | `tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, altObj, aziSun, aziMoon, altMoon` | arcus visionis |
| `sweDeltatEx` | `tjd, iflag` | ΔT in days |
| `sweLmtToLat` | `tjdLmt, geolon` | local apparent time JD |
| `sweLatToLmt` | `tjdLat, geolon` | local mean time JD |
| `sweSidtime0` | `tjdUt, eps, nut` | sidereal time |
| `sweCotransSp` | `lon, lat, dist, lonSpeed, latSpeed, distSpeed, eps` | transformed 6-vector |
| `sweRefrac` | `inalt, atpress, attemp, calcFlag` | refracted altitude |
| `sweRefracExtended` | `inalt, geoalt, atpress, attemp, lapseRate, calcFlag` | `[trueAlt, apparentAlt, refraction, dip]` |
| `sweDegnorm` | `x` | normalized degrees |
| `sweRadnorm` | `x` | normalized radians |
| `sweRadMidp` | `x1, x0` | midpoint radians |
| `sweDegMidp` | `x1, x0` | midpoint degrees |
| `sweSplitDeg` | `ddeg, roundflag` | `{sign, degrees, minutes, seconds, secondFraction}` |
| `sweCsnorm` | `p` | normalized centiseconds |
| `sweDifcsn` | `p1, p2` | normalized centisecond difference |
| `sweDifdegn` | `p1, p2` | normalized degree difference |
| `sweDifcs2n` | `p1, p2` | signed centisecond difference |
| `sweDifdeg2n` | `p1, p2` | signed degree difference |
| `sweDifrad2n` | `p1, p2` | signed radian difference |
| `sweCsroundsec` | `x` | rounded centiseconds |
| `sweD2l` | `x` | rounded integer |
| `sweDayOfWeek` | `jd` | Monday=0 … Sunday=6 |
| `sweCs2timestr` | `t, sep, suppressZero` | time string |
| `sweCs2lonlatstr` | `t, pchar, mchar` | longitude/latitude string |
| `sweCs2degstr` | `t` | degree string |
| `sweHeliacalPhenoUt` | `tjdUt, dgeo, datm, dobs, objectName, eventType, helflag` | 31-element heliacal data |
| `sweHeliacalUt` | `tjdUt, dgeo, datm, dobs, objectName, eventType, helflag` | visibility window / error fields |
| `sweVisLimitMag` | `tjdUt, dgeo, datm, dobs, objectName, helflag` | limiting magnitude / error fields |

`sweHousePos` uses the corrected six-argument form:

```ts
sweHousePos(armc, geolat, eps, hsys, longitude, latitude): number
```

It returns a fractional house position for the supplied ecliptic longitude/latitude;
values normally fall in the range 1..12, with the twelfth house just below 13.

## Ephemeris data

The package ships the `.se1` files and `sefstars.txt` under `assets/`.

- **iOS**: files are read from the library bundle.
- **Android**: on first use, matching `.se1`/`.txt` assets are copied to
  `files/ephe`; `swe_set_ephe_path` is called by the native bridge.
- **HarmonyOS**: files live under the HAR `resfile/ephe` directory; the HAR
  appends `/ephe` to the resource root during initialisation.

Keep `sefstars.txt` next to the `.se1` files. Fixed-star lookups fail when it is
missing.

## HarmonyOS

The HarmonyOS build is provided by the matching HAR/RNOH project. It compiles
the same `cpp/` and `swisseph/` sources as iOS and Android; only the ephemeris
path adapter differs because HarmonyOS resources live under `resfile/ephe`.

> **0.3.0 HarmonyOS status:** the matching HAR is rebuilt for 0.3.0 (Swiss
> Ephemeris 2.09.03, 96 public methods, 20 ephemeris assets, no `swetest.c`).
> Its bundled `cpp/` sources predate the latest native fixes, so rebuild the HAR
> from the current `cpp/` sources before shipping HarmonyOS.

- Put the ephemeris files in `swisseph/src/main/resources/resfile/ephe/`.
- The HAR keeps the existing path convention: its `setGlobalEphemerisPath()`
  appends `/ephe` to the `resfile` directory, and `getHarmonyResfilePath()`
  returns that directory. No extra call is needed from the application.
- After changing native sources or `.se1` assets, rebuild the HAR in DevEco
  Studio before publishing or embedding it in an application.

## Errors

Most calls throw a JavaScript `Error` when Swiss Ephemeris reports a negative
return value, and every native method rejects calls with too few arguments
before touching the values. The visibility helpers report failures in their
result instead: `sweHeliacalPhenoUt` puts the message in `error`, while
`sweHeliacalUt` and `sweVisLimitMag` set `error: true` plus an `errorCode`.
Check those fields before using the returned values.

## Versioning

- **0.3.x** bundles Swiss Ephemeris **2.09.03**. Results can differ from 0.2.x
  (SE 2.03), especially historical/future charts, ΔT handling, Placidus and
  fixed stars.
- `sweGetAyanamsa` now calls the ET native method; use
  `sweGetAyanamsaUt` when you already have UT.
- Fixed-star inputs are copied into a mutable native buffer before being passed
  to SE; this fixes the previous const-buffer write.
- `sweHousePos` changed to the six-argument form and is usable again.

## Coverage

All **96 public functions declared by `swephexp.h`** are exposed. That includes
chart calculation, houses and house position, nodes/apsides, fixed stars, phases,
azimuth/altitude, rise/set, heliacal visibility, eclipses and occultations,
orbital elements, astro models, atmospheric refraction, LMT/LAT, sidereal time,
date conversion, diagnostics and the `swe_cs*` / angle math helpers.

The header’s `swe_set_timeout` is commented out, and `swe_rise_transit` is not
declared in 2.09.03; there are no other public C functions left.

## Development

```bash
yarn install
yarn prepare     # react-native-builder-bob -> lib/
yarn typecheck
yarn lint
yarn test
```

Native builds require Xcode/CocoaPods, Android Gradle/CMake and the HarmonyOS
DevEco toolchain respectively; `lib/` alone is not a native build.

## License

This binding is released under the MIT License; see [LICENSE](LICENSE). Swiss
Ephemeris itself is distributed under its own license, so review the upstream
terms before redistributing the compiled library or data files.
