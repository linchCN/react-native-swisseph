"use strict";

import Native from './NativeSwisseph';
import SwissephLib from './Swisseph';
import { Platform } from 'react-native';
export function sweJulday(year, month, day, hour, gregflag) {
  return Native.sweJulday(year, month, day, hour, gregflag);
}
export function sweDeltat(tjd) {
  return Native.sweDeltat(tjd);
}
export function sweRevjul(julday, gregflag) {
  return Native.sweRevjul(julday, gregflag);
}
export function sweUtcTimeZone(iyear, imonth, iday, ihour, imin, isec, timezone) {
  return Native.sweUtcTimeZone(iyear, imonth, iday, ihour, imin, isec, timezone);
}
export function sweUtcToJd(year, month, day, hour, min, sec, gregflag) {
  return Native.sweUtcToJd(year, month, day, hour, min, sec, gregflag);
}
export function sweJdetToUtc(tjdEt, gregflag) {
  return Native.sweJdetToUtc(tjdEt, gregflag);
}
export function sweJdut1ToUtc(tjdUt, gregflag) {
  return Native.sweJdut1ToUtc(tjdUt, gregflag);
}
export function sweSetTopo(geolon, geolat, altitude) {
  Native.sweSetTopo(geolon, geolat, altitude);
}
export function sweGetPlanetName(ipl) {
  return Native.sweGetPlanetName(ipl);
}
export function sweCalcUt(tjdUt, ipl, iflag) {
  return Native.sweCalcUt(tjdUt, ipl, iflag);
}
export function sweCotrans(longitude, latitude, distance, eps) {
  return Native.sweCotrans(longitude, latitude, distance, eps);
}
export function sweCalc(tjd, ipl, iflag) {
  return Native.sweCalc(tjd, ipl, iflag);
}
export function sweHouses(tjdUt, iflag, geolat, geolon, hsys) {
  return Native.sweHouses(tjdUt, iflag, geolat, geolon, hsys);
}
export function sweHousesArmc(armc, geolat, eps, hsys) {
  return Native.sweHousesArmc(armc, geolat, eps, hsys);
}
export function sweHousePos(armc, geolat, eps, hsys, longitude, latitude) {
  return Native.sweHousePos(armc, geolat, eps, hsys, longitude, latitude);
}
export function sweSetSidMode(sidMode, t0, ayanT0) {
  return Native.sweSetSidMode(sidMode, t0, ayanT0);
}
export function sweGetAyanamsaUt(tjdUt) {
  return Native.sweGetAyanamsaUt(tjdUt);
}
export function sweSidtime(tjdUt) {
  return Native.sweSidtime(tjdUt);
}
export function sweGetAyanamsa(tjdEt) {
  return Native.sweGetAyanamsa(tjdEt);
}
export function sweFixstar(star, tjd, iflag) {
  return Native.sweFixstar(star, tjd, iflag);
}
export function sweFixstarUt(star, tjdUt, iflag) {
  return Native.sweFixstarUt(star, tjdUt, iflag);
}
export function sweHeliacalPhenoUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag) {
  return Native.sweHeliacalPhenoUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag);
}
export function sweHeliacalUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag) {
  return Native.sweHeliacalUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag);
}
export function sweVisLimitMag(tjdUt, dgeo, datm, dobs, objectName, helflag) {
  return Native.sweVisLimitMag(tjdUt, dgeo, datm, dobs, objectName, helflag);
}
export function sweNodApsUt(tjdUt, ipl, iflag, method) {
  return Native.sweNodApsUt(tjdUt, ipl, iflag, method);
}
export function sweHousesEx(tjdUt, iflag, geolat, geolon, hsys) {
  return Native.sweHousesEx(tjdUt, iflag, geolat, geolon, hsys);
}
export function sweHousesEx2(tjdUt, iflag, geolat, geolon, hsys) {
  return Native.sweHousesEx2(tjdUt, iflag, geolat, geolon, hsys);
}
export function sweHousesArmcEx2(armc, geolat, eps, hsys) {
  return Native.sweHousesArmcEx2(armc, geolat, eps, hsys);
}
export function sweGetAyanamsaEx(tjdEt, iflag) {
  return Native.sweGetAyanamsaEx(tjdEt, iflag);
}
export function sweGetAyanamsaExUt(tjdUt, iflag) {
  return Native.sweGetAyanamsaExUt(tjdUt, iflag);
}
export function sweGetAyanamsaName(sidMode) {
  return Native.sweGetAyanamsaName(sidMode);
}
export function sweFixstar2(star, tjd, iflag) {
  return Native.sweFixstar2(star, tjd, iflag);
}
export function sweFixstar2Ut(star, tjdUt, iflag) {
  return Native.sweFixstar2Ut(star, tjdUt, iflag);
}
export function sweFixstar2Mag(star) {
  return Native.sweFixstar2Mag(star);
}

/** SWE attr[20]: phase angle, phase, elongation, diameter, magnitude, ... */
export function swePheno(tjd, ipl, iflag) {
  return Native.swePheno(tjd, ipl, iflag);
}
export function swePhenoUt(tjdUt, ipl, iflag) {
  return Native.swePhenoUt(tjdUt, ipl, iflag);
}

/** Returns [azimuth, trueAltitude, apparentAltitude]. */
export function sweAzalt(tjdUt, calcFlag, geopos, atpress, attemp, xin) {
  return Native.sweAzalt(tjdUt, calcFlag, geopos, atpress, attemp, xin);
}

/** Returns [longitude, latitude, distance]. */
export function sweAzaltRev(tjdUt, calcFlag, geopos, xin) {
  return Native.sweAzaltRev(tjdUt, calcFlag, geopos, xin);
}
export function sweRiseTrans(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp) {
  return Native.sweRiseTrans(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp);
}
export function sweRiseTransTrueHor(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp, horhgt) {
  return Native.sweRiseTransTrueHor(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp, horhgt);
}
export function sweHouseName(hsys) {
  return Native.sweHouseName(hsys);
}
export function sweDateConversion(year, month, day, hour, calType) {
  return Native.sweDateConversion(year, month, day, hour, calType);
}
export function sweTimeEqu(tjdUt) {
  return Native.sweTimeEqu(tjdUt);
}
export function sweVersion() {
  return Native.sweVersion();
}
export function sweGetLibraryPath() {
  return Native.sweGetLibraryPath();
}
export function sweClose() {
  return Native.sweClose();
}
export function sweSetEphePath(path) {
  return Native.sweSetEphePath(path);
}
export function sweSetJplFile(fname) {
  return Native.sweSetJplFile(fname);
}
export function sweSetInterpolateNut(doInterpolate) {
  return Native.sweSetInterpolateNut(doInterpolate);
}
export function sweSetTidAcc(tacc) {
  return Native.sweSetTidAcc(tacc);
}
export function sweGetTidAcc() {
  return Native.sweGetTidAcc();
}
export function sweSetDeltaTUserdef(dt) {
  return Native.sweSetDeltaTUserdef(dt);
}
export function sweSetLapseRate(lapseRate) {
  return Native.sweSetLapseRate(lapseRate);
}
export function sweSetAstroModels(samod, iflag) {
  return Native.sweSetAstroModels(samod, iflag);
}
export function sweGetAstroModels(samod, iflag) {
  return Native.sweGetAstroModels(samod, iflag);
}
export function sweFixstarMag(star) {
  return Native.sweFixstarMag(star);
}
export function sweNodAps(tjdEt, ipl, iflag, method) {
  return Native.sweNodAps(tjdEt, ipl, iflag, method);
}
export function sweGauquelinSector(tUt, ipl, starname, iflag, imeth, geopos, atpress, attemp) {
  return Native.sweGauquelinSector(tUt, ipl, starname, iflag, imeth, geopos, atpress, attemp);
}
export function sweSolEclipseWhere(tjdUt, ifl) {
  return Native.sweSolEclipseWhere(tjdUt, ifl);
}
export function sweLunOccultWhere(tjdUt, ipl, starname, ifl) {
  return Native.sweLunOccultWhere(tjdUt, ipl, starname, ifl);
}
export function sweSolEclipseHow(tjdUt, ifl, geopos) {
  return Native.sweSolEclipseHow(tjdUt, ifl, geopos);
}
export function sweSolEclipseWhenLoc(tjdStart, ifl, geopos, backward) {
  return Native.sweSolEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}
export function sweLunOccultWhenLoc(tjdStart, ipl, starname, ifl, geopos, backward) {
  return Native.sweLunOccultWhenLoc(tjdStart, ipl, starname, ifl, geopos, backward);
}
export function sweSolEclipseWhenGlob(tjdStart, ifl, ifltype, backward) {
  return Native.sweSolEclipseWhenGlob(tjdStart, ifl, ifltype, backward);
}
export function sweLunOccultWhenGlob(tjdStart, ipl, starname, ifl, ifltype, backward) {
  return Native.sweLunOccultWhenGlob(tjdStart, ipl, starname, ifl, ifltype, backward);
}
export function sweLunEclipseHow(tjdUt, ifl, geopos) {
  return Native.sweLunEclipseHow(tjdUt, ifl, geopos);
}
export function sweLunEclipseWhen(tjdStart, ifl, ifltype, backward) {
  return Native.sweLunEclipseWhen(tjdStart, ifl, ifltype, backward);
}
export function sweLunEclipseWhenLoc(tjdStart, ifl, geopos, backward) {
  return Native.sweLunEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}
export function sweGetOrbitalElements(tjdEt, ipl, iflag) {
  return Native.sweGetOrbitalElements(tjdEt, ipl, iflag);
}
export function sweOrbitMaxMinTrueDistance(tjdEt, ipl, iflag) {
  return Native.sweOrbitMaxMinTrueDistance(tjdEt, ipl, iflag);
}
export function sweHeliacalAngle(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, aziSun, aziMoon, altMoon) {
  return Native.sweHeliacalAngle(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, aziSun, aziMoon, altMoon);
}
export function sweTopoArcusVisionis(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, altObj, aziSun, aziMoon, altMoon) {
  return Native.sweTopoArcusVisionis(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, altObj, aziSun, aziMoon, altMoon);
}
export function sweDeltatEx(tjd, iflag) {
  return Native.sweDeltatEx(tjd, iflag);
}
export function sweLmtToLat(tjdLmt, geolon) {
  return Native.sweLmtToLat(tjdLmt, geolon);
}
export function sweLatToLmt(tjdLat, geolon) {
  return Native.sweLatToLmt(tjdLat, geolon);
}
export function sweSidtime0(tjdUt, eps, nut) {
  return Native.sweSidtime0(tjdUt, eps, nut);
}
export function sweCotransSp(longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed, eps) {
  return Native.sweCotransSp(longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed, eps);
}
export function sweRefrac(inalt, atpress, attemp, calcFlag) {
  return Native.sweRefrac(inalt, atpress, attemp, calcFlag);
}
export function sweRefracExtended(inalt, geoalt, atpress, attemp, lapseRate, calcFlag) {
  return Native.sweRefracExtended(inalt, geoalt, atpress, attemp, lapseRate, calcFlag);
}
export function sweDegnorm(x) {
  return Native.sweDegnorm(x);
}
export function sweRadnorm(x) {
  return Native.sweRadnorm(x);
}
export function sweRadMidp(x1, x0) {
  return Native.sweRadMidp(x1, x0);
}
export function sweDegMidp(x1, x0) {
  return Native.sweDegMidp(x1, x0);
}
export function sweSplitDeg(ddeg, roundflag) {
  return Native.sweSplitDeg(ddeg, roundflag);
}
export function sweCsnorm(p) {
  return Native.sweCsnorm(p);
}
export function sweDifcsn(p1, p2) {
  return Native.sweDifcsn(p1, p2);
}
export function sweDifdegn(p1, p2) {
  return Native.sweDifdegn(p1, p2);
}
export function sweDifcs2n(p1, p2) {
  return Native.sweDifcs2n(p1, p2);
}
export function sweDifdeg2n(p1, p2) {
  return Native.sweDifdeg2n(p1, p2);
}
export function sweDifrad2n(p1, p2) {
  return Native.sweDifrad2n(p1, p2);
}
export function sweCsroundsec(x) {
  return Native.sweCsroundsec(x);
}
export function sweD2l(x) {
  return Native.sweD2l(x);
}
export function sweDayOfWeek(jd) {
  return Native.sweDayOfWeek(jd);
}
export function sweCs2timestr(t, sep, suppressZero) {
  return Native.sweCs2timestr(t, sep, suppressZero);
}
export function sweCs2lonlatstr(t, pchar, mchar) {
  return Native.sweCs2lonlatstr(t, pchar, mchar);
}
export function sweCs2degstr(t) {
  return Native.sweCs2degstr(t);
}

/** @internal Harmony-only resfile helper; not part of the documented public API. */
export function getHarmonyResfilePath() {
  // @ts-ignore
  if (Platform.OS === 'harmony') {
    return Native.getHarmonyResfilePath();
  }
  return '';
}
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
  ...SwissephLib
};
//# sourceMappingURL=index.js.map