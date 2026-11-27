import Native from './NativeSwisseph';
import type {
  CotransSpResult,
  EclipseHowResult,
  EclipseWhenLocResult,
  EclipseWhenResult,
  EclipseWhereResult,
  NodApsResult,
  OrbitDistanceResult,
  OrbitalElements,
  SplitDegResult,
} from './NativeSwisseph';
import SwissephLib from './Swisseph';
import { Platform } from 'react-native';

export function sweJulday(
  year: number,
  month: number,
  day: number,
  hour: number,
  gregflag: number
): number {
  return Native.sweJulday(year, month, day, hour, gregflag);
}

export function sweDeltat(tjd: number): number {
  return Native.sweDeltat(tjd);
}

export function sweRevjul(
  julday: number,
  gregflag: number
): { year: number; month: number; day: number; hour: number } {
  return Native.sweRevjul(julday, gregflag);
}

export function sweUtcTimeZone(
  iyear: number,
  imonth: number,
  iday: number,
  ihour: number,
  imin: number,
  isec: number,
  timezone: number
): {
  year: number;
  month: number;
  day: number;
  hour: number;
  minute: number;
  second: number;
} {
  return Native.sweUtcTimeZone(
    iyear,
    imonth,
    iday,
    ihour,
    imin,
    isec,
    timezone
  );
}

export function sweUtcToJd(
  year: number,
  month: number,
  day: number,
  hour: number,
  min: number,
  sec: number,
  gregflag: number
): { tjdEt: number; tjdUt: number } {
  return Native.sweUtcToJd(year, month, day, hour, min, sec, gregflag);
}

export function sweJdetToUtc(
  tjdEt: number,
  gregflag: number
): {
  year: number;
  month: number;
  day: number;
  hour: number;
  minute: number;
  second: number;
} {
  return Native.sweJdetToUtc(tjdEt, gregflag);
}

export function sweJdut1ToUtc(
  tjdUt: number,
  gregflag: number
): {
  year: number;
  month: number;
  day: number;
  hour: number;
  minute: number;
  second: number;
} {
  return Native.sweJdut1ToUtc(tjdUt, gregflag);
}

export function sweSetTopo(
  geolon: number,
  geolat: number,
  altitude: number
): void {
  Native.sweSetTopo(geolon, geolat, altitude);
}

export function sweGetPlanetName(ipl: number): string {
  return Native.sweGetPlanetName(ipl);
}

export function sweCalcUt(
  tjdUt: number,
  ipl: number,
  iflag: number
): {
  longitude: number;
  latitude: number;
  distance: number;
  longitudeSpeed: number;
  latitudeSpeed: number;
  distanceSpeed: number;
} {
  return Native.sweCalcUt(tjdUt, ipl, iflag);
}

export function sweCotrans(
  longitude: number,
  latitude: number,
  distance: number,
  eps: number
): { longitude: number; latitude: number; distance: number } {
  return Native.sweCotrans(longitude, latitude, distance, eps);
}

export function sweCalc(
  tjd: number,
  ipl: number,
  iflag: number
): {
  longitude: number;
  latitude: number;
  distance: number;
  longitudeSpeed: number;
  latitudeSpeed: number;
  distanceSpeed: number;
} {
  return Native.sweCalc(tjd, ipl, iflag);
}

export function sweHouses(
  tjdUt: number,
  iflag: number,
  geolat: number,
  geolon: number,
  hsys: string
): { cusp: number[]; ascmc: number[] } {
  return Native.sweHouses(tjdUt, iflag, geolat, geolon, hsys);
}

export function sweHousesArmc(
  armc: number,
  geolat: number,
  eps: number,
  hsys: string
): { cusp: number[]; ascmc: number[] } {
  return Native.sweHousesArmc(armc, geolat, eps, hsys);
}

export function sweHousePos(
  armc: number,
  geolat: number,
  eps: number,
  hsys: string,
  longitude: number,
  latitude: number
): number {
  return Native.sweHousePos(armc, geolat, eps, hsys, longitude, latitude);
}

export function sweSetSidMode(
  sidMode: number,
  t0: number,
  ayanT0: number
): void {
  return Native.sweSetSidMode(sidMode, t0, ayanT0);
}

export function sweGetAyanamsaUt(tjdUt: number): number {
  return Native.sweGetAyanamsaUt(tjdUt);
}

export function sweSidtime(tjdUt: number): number {
  return Native.sweSidtime(tjdUt);
}

export function sweGetAyanamsa(tjdEt: number): number {
  return Native.sweGetAyanamsa(tjdEt);
}

export function sweFixstar(
  star: string,
  tjd: number,
  iflag: number
): {
  longitude: number;
  latitude: number;
  distance: number;
} {
  return Native.sweFixstar(star, tjd, iflag);
}

export function sweFixstarUt(
  star: string,
  tjdUt: number,
  iflag: number
): {
  longitude: number;
  latitude: number;
  distance: number;
} {
  return Native.sweFixstarUt(star, tjdUt, iflag);
}

export function sweHeliacalPhenoUt(
  tjdUt: number,
  dgeo: number[],
  datm: number[],
  dobs: number[],
  objectName: string,
  eventType: number,
  helflag: number
): {
  tcAltitude: number;
  tcApparentAltitude: number;
  gcAltitude: number;
  azimuth: number;
  tcSunAltitude: number;
  sunAzimuth: number;
  tcActualVisibleArc: number;
  gcActualVisibleArc: number;
  objectToSunAzimuth: number;
  objectToSunLongitude: number;
  extinction: number;
  tcMinVisibleArc: number;
  firstVisible: number;
  bestVisible: number;
  endVisible: number;
  yallopBestVisible: number;
  moonCresentWidth: number;
  yallopValue: number;
  yallopCriterion: number;
  parallax: number;
  magnitude: number;
  rise: number;
  riseSet: number;
  riseObjectToSun: number;
  visibleDuration: number;
  moonCresetLength: number;
  elong: number;
  illumination: number;
  kOZ: number;
  ka: number;
  ksumm: number;
  error?: string;
} {
  return Native.sweHeliacalPhenoUt(
    tjdUt,
    dgeo,
    datm,
    dobs,
    objectName,
    eventType,
    helflag
  );
}

export function sweHeliacalUt(
  tjdUt: number,
  dgeo: number[],
  datm: number[],
  dobs: number[],
  objectName: string,
  eventType: number,
  helflag: number
): {
  error?: boolean;
  errorCode?: number;
  startVisible?: number;
  bestVisible?: number;
  endVisible?: number;
} {
  return Native.sweHeliacalUt(
    tjdUt,
    dgeo,
    datm,
    dobs,
    objectName,
    eventType,
    helflag
  );
}

export function sweVisLimitMag(
  tjdUt: number,
  dgeo: number[],
  datm: number[],
  dobs: number[],
  objectName: string,
  helflag: number
): {
  error?: boolean;
  errorCode?: number;
  vissualMagnitudeLimit?: number;
  AltO?: number;
  AziO?: number;
  AltS?: number;
  AziS?: number;
  AltM?: number;
  AziM?: number;
} {
  return Native.sweVisLimitMag(tjdUt, dgeo, datm, dobs, objectName, helflag);
}

export function sweNodApsUt(
  tjdUt: number,
  ipl: number,
  iflag: number,
  method: number
): {
  ascending: number[];
  descending: number[];
  perihelion: number[];
  aphelion: number[];
} {
  return Native.sweNodApsUt(tjdUt, ipl, iflag, method);
}

export function sweHousesEx(
  tjdUt: number,
  iflag: number,
  geolat: number,
  geolon: number,
  hsys: string
): { cusp: number[]; ascmc: number[] } {
  return Native.sweHousesEx(tjdUt, iflag, geolat, geolon, hsys);
}

export function sweHousesEx2(
  tjdUt: number,
  iflag: number,
  geolat: number,
  geolon: number,
  hsys: string
): {
  cusp: number[];
  ascmc: number[];
  cuspSpeed: number[];
  ascmcSpeed: number[];
} {
  return Native.sweHousesEx2(tjdUt, iflag, geolat, geolon, hsys);
}

export function sweHousesArmcEx2(
  armc: number,
  geolat: number,
  eps: number,
  hsys: string
): {
  cusp: number[];
  ascmc: number[];
  cuspSpeed: number[];
  ascmcSpeed: number[];
} {
  return Native.sweHousesArmcEx2(armc, geolat, eps, hsys);
}

export function sweGetAyanamsaEx(tjdEt: number, iflag: number): number {
  return Native.sweGetAyanamsaEx(tjdEt, iflag);
}

export function sweGetAyanamsaExUt(tjdUt: number, iflag: number): number {
  return Native.sweGetAyanamsaExUt(tjdUt, iflag);
}

export function sweGetAyanamsaName(sidMode: number): string {
  return Native.sweGetAyanamsaName(sidMode);
}

export function sweFixstar2(
  star: string,
  tjd: number,
  iflag: number
): { longitude: number; latitude: number; distance: number } {
  return Native.sweFixstar2(star, tjd, iflag);
}

export function sweFixstar2Ut(
  star: string,
  tjdUt: number,
  iflag: number
): { longitude: number; latitude: number; distance: number } {
  return Native.sweFixstar2Ut(star, tjdUt, iflag);
}

export function sweFixstar2Mag(star: string): number {
  return Native.sweFixstar2Mag(star);
}

/** SWE attr[20]: phase angle, phase, elongation, diameter, magnitude, ... */
export function swePheno(tjd: number, ipl: number, iflag: number): number[] {
  return Native.swePheno(tjd, ipl, iflag);
}

export function swePhenoUt(
  tjdUt: number,
  ipl: number,
  iflag: number
): number[] {
  return Native.swePhenoUt(tjdUt, ipl, iflag);
}

/** Returns [azimuth, trueAltitude, apparentAltitude]. */
export function sweAzalt(
  tjdUt: number,
  calcFlag: number,
  geopos: number[],
  atpress: number,
  attemp: number,
  xin: number[]
): number[] {
  return Native.sweAzalt(tjdUt, calcFlag, geopos, atpress, attemp, xin);
}

/** Returns [longitude, latitude, distance]. */
export function sweAzaltRev(
  tjdUt: number,
  calcFlag: number,
  geopos: number[],
  xin: number[]
): number[] {
  return Native.sweAzaltRev(tjdUt, calcFlag, geopos, xin);
}

export function sweRiseTrans(
  tjdUt: number,
  ipl: number,
  starname: string,
  epheflag: number,
  rsmi: number,
  geopos: number[],
  atpress: number,
  attemp: number
): { tret: number; retflag: number } {
  return Native.sweRiseTrans(
    tjdUt,
    ipl,
    starname,
    epheflag,
    rsmi,
    geopos,
    atpress,
    attemp
  );
}

export function sweRiseTransTrueHor(
  tjdUt: number,
  ipl: number,
  starname: string,
  epheflag: number,
  rsmi: number,
  geopos: number[],
  atpress: number,
  attemp: number,
  horhgt: number
): { tret: number; retflag: number } {
  return Native.sweRiseTransTrueHor(
    tjdUt,
    ipl,
    starname,
    epheflag,
    rsmi,
    geopos,
    atpress,
    attemp,
    horhgt
  );
}

export function sweHouseName(hsys: number): string {
  return Native.sweHouseName(hsys);
}

export function sweDateConversion(
  year: number,
  month: number,
  day: number,
  hour: number,
  calType: string
): number {
  return Native.sweDateConversion(year, month, day, hour, calType);
}

export function sweTimeEqu(tjdUt: number): number {
  return Native.sweTimeEqu(tjdUt);
}

export function sweVersion(): string {
  return Native.sweVersion();
}

export function sweGetLibraryPath(): string {
  return Native.sweGetLibraryPath();
}

export function sweClose(): void {
  return Native.sweClose();
}

export function sweSetEphePath(path: string): void {
  return Native.sweSetEphePath(path);
}

export function sweSetJplFile(fname: string): void {
  return Native.sweSetJplFile(fname);
}

export function sweSetInterpolateNut(doInterpolate: boolean): void {
  return Native.sweSetInterpolateNut(doInterpolate);
}

export function sweSetTidAcc(tacc: number): void {
  return Native.sweSetTidAcc(tacc);
}

export function sweGetTidAcc(): number {
  return Native.sweGetTidAcc();
}

export function sweSetDeltaTUserdef(dt: number): void {
  return Native.sweSetDeltaTUserdef(dt);
}

export function sweSetLapseRate(lapseRate: number): void {
  return Native.sweSetLapseRate(lapseRate);
}

export function sweSetAstroModels(samod: string, iflag: number): void {
  return Native.sweSetAstroModels(samod, iflag);
}

export function sweGetAstroModels(samod: string, iflag: number): string {
  return Native.sweGetAstroModels(samod, iflag);
}

export function sweFixstarMag(star: string): number {
  return Native.sweFixstarMag(star);
}

export function sweNodAps(
  tjdEt: number,
  ipl: number,
  iflag: number,
  method: number
): NodApsResult {
  return Native.sweNodAps(tjdEt, ipl, iflag, method);
}

export function sweGauquelinSector(
  tUt: number,
  ipl: number,
  starname: string,
  iflag: number,
  imeth: number,
  geopos: number[],
  atpress: number,
  attemp: number
): number {
  return Native.sweGauquelinSector(
    tUt,
    ipl,
    starname,
    iflag,
    imeth,
    geopos,
    atpress,
    attemp
  );
}

export function sweSolEclipseWhere(
  tjdUt: number,
  ifl: number
): EclipseWhereResult {
  return Native.sweSolEclipseWhere(tjdUt, ifl);
}

export function sweLunOccultWhere(
  tjdUt: number,
  ipl: number,
  starname: string,
  ifl: number
): EclipseWhereResult {
  return Native.sweLunOccultWhere(tjdUt, ipl, starname, ifl);
}

export function sweSolEclipseHow(
  tjdUt: number,
  ifl: number,
  geopos: number[]
): EclipseHowResult {
  return Native.sweSolEclipseHow(tjdUt, ifl, geopos);
}

export function sweSolEclipseWhenLoc(
  tjdStart: number,
  ifl: number,
  geopos: number[],
  backward: number
): EclipseWhenLocResult {
  return Native.sweSolEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}

export function sweLunOccultWhenLoc(
  tjdStart: number,
  ipl: number,
  starname: string,
  ifl: number,
  geopos: number[],
  backward: number
): EclipseWhenLocResult {
  return Native.sweLunOccultWhenLoc(
    tjdStart,
    ipl,
    starname,
    ifl,
    geopos,
    backward
  );
}

export function sweSolEclipseWhenGlob(
  tjdStart: number,
  ifl: number,
  ifltype: number,
  backward: number
): EclipseWhenResult {
  return Native.sweSolEclipseWhenGlob(tjdStart, ifl, ifltype, backward);
}

export function sweLunOccultWhenGlob(
  tjdStart: number,
  ipl: number,
  starname: string,
  ifl: number,
  ifltype: number,
  backward: number
): EclipseWhenResult {
  return Native.sweLunOccultWhenGlob(
    tjdStart,
    ipl,
    starname,
    ifl,
    ifltype,
    backward
  );
}

export function sweLunEclipseHow(
  tjdUt: number,
  ifl: number,
  geopos: number[]
): EclipseHowResult {
  return Native.sweLunEclipseHow(tjdUt, ifl, geopos);
}

export function sweLunEclipseWhen(
  tjdStart: number,
  ifl: number,
  ifltype: number,
  backward: number
): EclipseWhenResult {
  return Native.sweLunEclipseWhen(tjdStart, ifl, ifltype, backward);
}

export function sweLunEclipseWhenLoc(
  tjdStart: number,
  ifl: number,
  geopos: number[],
  backward: number
): EclipseWhenLocResult {
  return Native.sweLunEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}

export function sweGetOrbitalElements(
  tjdEt: number,
  ipl: number,
  iflag: number
): OrbitalElements {
  return Native.sweGetOrbitalElements(tjdEt, ipl, iflag);
}

export function sweOrbitMaxMinTrueDistance(
  tjdEt: number,
  ipl: number,
  iflag: number
): OrbitDistanceResult {
  return Native.sweOrbitMaxMinTrueDistance(tjdEt, ipl, iflag);
}

export function sweHeliacalAngle(
  tjdUt: number,
  dgeo: number[],
  datm: number[],
  dobs: number[],
  helflag: number,
  mag: number,
  aziObj: number,
  aziSun: number,
  aziMoon: number,
  altMoon: number
): number[] {
  return Native.sweHeliacalAngle(
    tjdUt,
    dgeo,
    datm,
    dobs,
    helflag,
    mag,
    aziObj,
    aziSun,
    aziMoon,
    altMoon
  );
}

export function sweTopoArcusVisionis(
  tjdUt: number,
  dgeo: number[],
  datm: number[],
  dobs: number[],
  helflag: number,
  mag: number,
  aziObj: number,
  altObj: number,
  aziSun: number,
  aziMoon: number,
  altMoon: number
): number {
  return Native.sweTopoArcusVisionis(
    tjdUt,
    dgeo,
    datm,
    dobs,
    helflag,
    mag,
    aziObj,
    altObj,
    aziSun,
    aziMoon,
    altMoon
  );
}

export function sweDeltatEx(tjd: number, iflag: number): number {
  return Native.sweDeltatEx(tjd, iflag);
}

export function sweLmtToLat(tjdLmt: number, geolon: number): number {
  return Native.sweLmtToLat(tjdLmt, geolon);
}

export function sweLatToLmt(tjdLat: number, geolon: number): number {
  return Native.sweLatToLmt(tjdLat, geolon);
}

export function sweSidtime0(tjdUt: number, eps: number, nut: number): number {
  return Native.sweSidtime0(tjdUt, eps, nut);
}

export function sweCotransSp(
  longitude: number,
  latitude: number,
  distance: number,
  longitudeSpeed: number,
  latitudeSpeed: number,
  distanceSpeed: number,
  eps: number
): CotransSpResult {
  return Native.sweCotransSp(
    longitude,
    latitude,
    distance,
    longitudeSpeed,
    latitudeSpeed,
    distanceSpeed,
    eps
  );
}

export function sweRefrac(
  inalt: number,
  atpress: number,
  attemp: number,
  calcFlag: number
): number {
  return Native.sweRefrac(inalt, atpress, attemp, calcFlag);
}

export function sweRefracExtended(
  inalt: number,
  geoalt: number,
  atpress: number,
  attemp: number,
  lapseRate: number,
  calcFlag: number
): number[] {
  return Native.sweRefracExtended(
    inalt,
    geoalt,
    atpress,
    attemp,
    lapseRate,
    calcFlag
  );
}

export function sweDegnorm(x: number): number {
  return Native.sweDegnorm(x);
}

export function sweRadnorm(x: number): number {
  return Native.sweRadnorm(x);
}

export function sweRadMidp(x1: number, x0: number): number {
  return Native.sweRadMidp(x1, x0);
}

export function sweDegMidp(x1: number, x0: number): number {
  return Native.sweDegMidp(x1, x0);
}

export function sweSplitDeg(ddeg: number, roundflag: number): SplitDegResult {
  return Native.sweSplitDeg(ddeg, roundflag);
}

export function sweCsnorm(p: number): number {
  return Native.sweCsnorm(p);
}

export function sweDifcsn(p1: number, p2: number): number {
  return Native.sweDifcsn(p1, p2);
}

export function sweDifdegn(p1: number, p2: number): number {
  return Native.sweDifdegn(p1, p2);
}

export function sweDifcs2n(p1: number, p2: number): number {
  return Native.sweDifcs2n(p1, p2);
}

export function sweDifdeg2n(p1: number, p2: number): number {
  return Native.sweDifdeg2n(p1, p2);
}

export function sweDifrad2n(p1: number, p2: number): number {
  return Native.sweDifrad2n(p1, p2);
}

export function sweCsroundsec(x: number): number {
  return Native.sweCsroundsec(x);
}

export function sweD2l(x: number): number {
  return Native.sweD2l(x);
}

export function sweDayOfWeek(jd: number): number {
  return Native.sweDayOfWeek(jd);
}

export function sweCs2timestr(
  t: number,
  sep: number,
  suppressZero: boolean
): string {
  return Native.sweCs2timestr(t, sep, suppressZero);
}

export function sweCs2lonlatstr(
  t: number,
  pchar: string,
  mchar: string
): string {
  return Native.sweCs2lonlatstr(t, pchar, mchar);
}

export function sweCs2degstr(t: number): string {
  return Native.sweCs2degstr(t);
}

/** @internal Harmony-only resfile helper; not part of the documented public API. */
export function getHarmonyResfilePath(): string {
  // @ts-ignore
  if (Platform.OS === 'harmony') {
    return Native.getHarmonyResfilePath();
  }
  return '';
}

export type {
  CotransSpResult,
  EclipseHowResult,
  EclipseWhenLocResult,
  EclipseWhenResult,
  EclipseWhereResult,
  NodApsResult,
  OrbitDistanceResult,
  OrbitalElements,
  SplitDegResult,
} from './NativeSwisseph';

export const Swisseph = SwissephLib;

export default {
  sweJulday,
  sweDeltat,
  sweRevjul,
  sweUtcToJd,
  sweUtcTimeZone,
  sweJdetToUtc,
  sweJdut1ToUtc,
  sweSetTopo,
  sweGetPlanetName,
  sweCalcUt,
  sweCotrans,
  sweCalc,
  sweHouses,
  sweHousesArmc,
  sweHousePos,
  sweSetSidMode,
  sweGetAyanamsaUt,
  sweSidtime,
  sweGetAyanamsa,
  sweFixstar,
  sweFixstarUt,
  sweHeliacalPhenoUt,
  sweHeliacalUt,
  sweVisLimitMag,
  sweNodApsUt,
  sweHousesEx,
  sweHousesEx2,
  sweHousesArmcEx2,
  sweGetAyanamsaEx,
  sweGetAyanamsaExUt,
  sweGetAyanamsaName,
  sweFixstar2,
  sweFixstar2Ut,
  sweFixstar2Mag,
  swePheno,
  swePhenoUt,
  sweAzalt,
  sweAzaltRev,
  sweRiseTrans,
  sweRiseTransTrueHor,
  sweHouseName,
  sweDateConversion,
  sweTimeEqu,
  sweVersion,
  sweGetLibraryPath,
  sweClose,
  sweSetEphePath,
  sweSetJplFile,
  sweSetInterpolateNut,
  sweSetTidAcc,
  sweGetTidAcc,
  sweSetDeltaTUserdef,
  sweSetLapseRate,
  sweSetAstroModels,
  sweGetAstroModels,
  sweFixstarMag,
  sweNodAps,
  sweGauquelinSector,
  sweSolEclipseWhere,
  sweLunOccultWhere,
  sweSolEclipseHow,
  sweSolEclipseWhenLoc,
  sweLunOccultWhenLoc,
  sweSolEclipseWhenGlob,
  sweLunOccultWhenGlob,
  sweLunEclipseHow,
  sweLunEclipseWhen,
  sweLunEclipseWhenLoc,
  sweGetOrbitalElements,
  sweOrbitMaxMinTrueDistance,
  sweHeliacalAngle,
  sweTopoArcusVisionis,
  sweDeltatEx,
  sweLmtToLat,
  sweLatToLmt,
  sweSidtime0,
  sweCotransSp,
  sweRefrac,
  sweRefracExtended,
  sweDegnorm,
  sweRadnorm,
  sweRadMidp,
  sweDegMidp,
  sweSplitDeg,
  sweCsnorm,
  sweDifcsn,
  sweDifdegn,
  sweDifcs2n,
  sweDifdeg2n,
  sweDifrad2n,
  sweCsroundsec,
  sweD2l,
  sweDayOfWeek,
  sweCs2timestr,
  sweCs2lonlatstr,
  sweCs2degstr,
  getHarmonyResfilePath,
  ...SwissephLib,
};
