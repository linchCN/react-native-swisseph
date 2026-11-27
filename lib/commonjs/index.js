"use strict";

Object.defineProperty(exports, "__esModule", {
  value: true
});
exports.default = exports.Swisseph = void 0;
exports.getHarmonyResfilePath = getHarmonyResfilePath;
exports.sweAzalt = sweAzalt;
exports.sweAzaltRev = sweAzaltRev;
exports.sweCalc = sweCalc;
exports.sweCalcUt = sweCalcUt;
exports.sweClose = sweClose;
exports.sweCotrans = sweCotrans;
exports.sweCotransSp = sweCotransSp;
exports.sweCs2degstr = sweCs2degstr;
exports.sweCs2lonlatstr = sweCs2lonlatstr;
exports.sweCs2timestr = sweCs2timestr;
exports.sweCsnorm = sweCsnorm;
exports.sweCsroundsec = sweCsroundsec;
exports.sweD2l = sweD2l;
exports.sweDateConversion = sweDateConversion;
exports.sweDayOfWeek = sweDayOfWeek;
exports.sweDegMidp = sweDegMidp;
exports.sweDegnorm = sweDegnorm;
exports.sweDeltat = sweDeltat;
exports.sweDeltatEx = sweDeltatEx;
exports.sweDifcs2n = sweDifcs2n;
exports.sweDifcsn = sweDifcsn;
exports.sweDifdeg2n = sweDifdeg2n;
exports.sweDifdegn = sweDifdegn;
exports.sweDifrad2n = sweDifrad2n;
exports.sweFixstar = sweFixstar;
exports.sweFixstar2 = sweFixstar2;
exports.sweFixstar2Mag = sweFixstar2Mag;
exports.sweFixstar2Ut = sweFixstar2Ut;
exports.sweFixstarMag = sweFixstarMag;
exports.sweFixstarUt = sweFixstarUt;
exports.sweGauquelinSector = sweGauquelinSector;
exports.sweGetAstroModels = sweGetAstroModels;
exports.sweGetAyanamsa = sweGetAyanamsa;
exports.sweGetAyanamsaEx = sweGetAyanamsaEx;
exports.sweGetAyanamsaExUt = sweGetAyanamsaExUt;
exports.sweGetAyanamsaName = sweGetAyanamsaName;
exports.sweGetAyanamsaUt = sweGetAyanamsaUt;
exports.sweGetLibraryPath = sweGetLibraryPath;
exports.sweGetOrbitalElements = sweGetOrbitalElements;
exports.sweGetPlanetName = sweGetPlanetName;
exports.sweGetTidAcc = sweGetTidAcc;
exports.sweHeliacalAngle = sweHeliacalAngle;
exports.sweHeliacalPhenoUt = sweHeliacalPhenoUt;
exports.sweHeliacalUt = sweHeliacalUt;
exports.sweHouseName = sweHouseName;
exports.sweHousePos = sweHousePos;
exports.sweHouses = sweHouses;
exports.sweHousesArmc = sweHousesArmc;
exports.sweHousesArmcEx2 = sweHousesArmcEx2;
exports.sweHousesEx = sweHousesEx;
exports.sweHousesEx2 = sweHousesEx2;
exports.sweJdetToUtc = sweJdetToUtc;
exports.sweJdut1ToUtc = sweJdut1ToUtc;
exports.sweJulday = sweJulday;
exports.sweLatToLmt = sweLatToLmt;
exports.sweLmtToLat = sweLmtToLat;
exports.sweLunEclipseHow = sweLunEclipseHow;
exports.sweLunEclipseWhen = sweLunEclipseWhen;
exports.sweLunEclipseWhenLoc = sweLunEclipseWhenLoc;
exports.sweLunOccultWhenGlob = sweLunOccultWhenGlob;
exports.sweLunOccultWhenLoc = sweLunOccultWhenLoc;
exports.sweLunOccultWhere = sweLunOccultWhere;
exports.sweNodAps = sweNodAps;
exports.sweNodApsUt = sweNodApsUt;
exports.sweOrbitMaxMinTrueDistance = sweOrbitMaxMinTrueDistance;
exports.swePheno = swePheno;
exports.swePhenoUt = swePhenoUt;
exports.sweRadMidp = sweRadMidp;
exports.sweRadnorm = sweRadnorm;
exports.sweRefrac = sweRefrac;
exports.sweRefracExtended = sweRefracExtended;
exports.sweRevjul = sweRevjul;
exports.sweRiseTrans = sweRiseTrans;
exports.sweRiseTransTrueHor = sweRiseTransTrueHor;
exports.sweSetAstroModels = sweSetAstroModels;
exports.sweSetDeltaTUserdef = sweSetDeltaTUserdef;
exports.sweSetEphePath = sweSetEphePath;
exports.sweSetInterpolateNut = sweSetInterpolateNut;
exports.sweSetJplFile = sweSetJplFile;
exports.sweSetLapseRate = sweSetLapseRate;
exports.sweSetSidMode = sweSetSidMode;
exports.sweSetTidAcc = sweSetTidAcc;
exports.sweSetTopo = sweSetTopo;
exports.sweSidtime = sweSidtime;
exports.sweSidtime0 = sweSidtime0;
exports.sweSolEclipseHow = sweSolEclipseHow;
exports.sweSolEclipseWhenGlob = sweSolEclipseWhenGlob;
exports.sweSolEclipseWhenLoc = sweSolEclipseWhenLoc;
exports.sweSolEclipseWhere = sweSolEclipseWhere;
exports.sweSplitDeg = sweSplitDeg;
exports.sweTimeEqu = sweTimeEqu;
exports.sweTopoArcusVisionis = sweTopoArcusVisionis;
exports.sweUtcTimeZone = sweUtcTimeZone;
exports.sweUtcToJd = sweUtcToJd;
exports.sweVersion = sweVersion;
exports.sweVisLimitMag = sweVisLimitMag;
var _NativeSwisseph = _interopRequireDefault(require("./NativeSwisseph"));
var _Swisseph = _interopRequireDefault(require("./Swisseph"));
var _reactNative = require("react-native");
function _interopRequireDefault(e) { return e && e.__esModule ? e : { default: e }; }
function sweJulday(year, month, day, hour, gregflag) {
  return _NativeSwisseph.default.sweJulday(year, month, day, hour, gregflag);
}
function sweDeltat(tjd) {
  return _NativeSwisseph.default.sweDeltat(tjd);
}
function sweRevjul(julday, gregflag) {
  return _NativeSwisseph.default.sweRevjul(julday, gregflag);
}
function sweUtcTimeZone(iyear, imonth, iday, ihour, imin, isec, timezone) {
  return _NativeSwisseph.default.sweUtcTimeZone(iyear, imonth, iday, ihour, imin, isec, timezone);
}
function sweUtcToJd(year, month, day, hour, min, sec, gregflag) {
  return _NativeSwisseph.default.sweUtcToJd(year, month, day, hour, min, sec, gregflag);
}
function sweJdetToUtc(tjdEt, gregflag) {
  return _NativeSwisseph.default.sweJdetToUtc(tjdEt, gregflag);
}
function sweJdut1ToUtc(tjdUt, gregflag) {
  return _NativeSwisseph.default.sweJdut1ToUtc(tjdUt, gregflag);
}
function sweSetTopo(geolon, geolat, altitude) {
  _NativeSwisseph.default.sweSetTopo(geolon, geolat, altitude);
}
function sweGetPlanetName(ipl) {
  return _NativeSwisseph.default.sweGetPlanetName(ipl);
}
function sweCalcUt(tjdUt, ipl, iflag) {
  return _NativeSwisseph.default.sweCalcUt(tjdUt, ipl, iflag);
}
function sweCotrans(longitude, latitude, distance, eps) {
  return _NativeSwisseph.default.sweCotrans(longitude, latitude, distance, eps);
}
function sweCalc(tjd, ipl, iflag) {
  return _NativeSwisseph.default.sweCalc(tjd, ipl, iflag);
}
function sweHouses(tjdUt, iflag, geolat, geolon, hsys) {
  return _NativeSwisseph.default.sweHouses(tjdUt, iflag, geolat, geolon, hsys);
}
function sweHousesArmc(armc, geolat, eps, hsys) {
  return _NativeSwisseph.default.sweHousesArmc(armc, geolat, eps, hsys);
}
function sweHousePos(armc, geolat, eps, hsys, longitude, latitude) {
  return _NativeSwisseph.default.sweHousePos(armc, geolat, eps, hsys, longitude, latitude);
}
function sweSetSidMode(sidMode, t0, ayanT0) {
  return _NativeSwisseph.default.sweSetSidMode(sidMode, t0, ayanT0);
}
function sweGetAyanamsaUt(tjdUt) {
  return _NativeSwisseph.default.sweGetAyanamsaUt(tjdUt);
}
function sweSidtime(tjdUt) {
  return _NativeSwisseph.default.sweSidtime(tjdUt);
}
function sweGetAyanamsa(tjdEt) {
  return _NativeSwisseph.default.sweGetAyanamsa(tjdEt);
}
function sweFixstar(star, tjd, iflag) {
  return _NativeSwisseph.default.sweFixstar(star, tjd, iflag);
}
function sweFixstarUt(star, tjdUt, iflag) {
  return _NativeSwisseph.default.sweFixstarUt(star, tjdUt, iflag);
}
function sweHeliacalPhenoUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag) {
  return _NativeSwisseph.default.sweHeliacalPhenoUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag);
}
function sweHeliacalUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag) {
  return _NativeSwisseph.default.sweHeliacalUt(tjdUt, dgeo, datm, dobs, objectName, eventType, helflag);
}
function sweVisLimitMag(tjdUt, dgeo, datm, dobs, objectName, helflag) {
  return _NativeSwisseph.default.sweVisLimitMag(tjdUt, dgeo, datm, dobs, objectName, helflag);
}
function sweNodApsUt(tjdUt, ipl, iflag, method) {
  return _NativeSwisseph.default.sweNodApsUt(tjdUt, ipl, iflag, method);
}
function sweHousesEx(tjdUt, iflag, geolat, geolon, hsys) {
  return _NativeSwisseph.default.sweHousesEx(tjdUt, iflag, geolat, geolon, hsys);
}
function sweHousesEx2(tjdUt, iflag, geolat, geolon, hsys) {
  return _NativeSwisseph.default.sweHousesEx2(tjdUt, iflag, geolat, geolon, hsys);
}
function sweHousesArmcEx2(armc, geolat, eps, hsys) {
  return _NativeSwisseph.default.sweHousesArmcEx2(armc, geolat, eps, hsys);
}
function sweGetAyanamsaEx(tjdEt, iflag) {
  return _NativeSwisseph.default.sweGetAyanamsaEx(tjdEt, iflag);
}
function sweGetAyanamsaExUt(tjdUt, iflag) {
  return _NativeSwisseph.default.sweGetAyanamsaExUt(tjdUt, iflag);
}
function sweGetAyanamsaName(sidMode) {
  return _NativeSwisseph.default.sweGetAyanamsaName(sidMode);
}
function sweFixstar2(star, tjd, iflag) {
  return _NativeSwisseph.default.sweFixstar2(star, tjd, iflag);
}
function sweFixstar2Ut(star, tjdUt, iflag) {
  return _NativeSwisseph.default.sweFixstar2Ut(star, tjdUt, iflag);
}
function sweFixstar2Mag(star) {
  return _NativeSwisseph.default.sweFixstar2Mag(star);
}

/** SWE attr[20]: phase angle, phase, elongation, diameter, magnitude, ... */
function swePheno(tjd, ipl, iflag) {
  return _NativeSwisseph.default.swePheno(tjd, ipl, iflag);
}
function swePhenoUt(tjdUt, ipl, iflag) {
  return _NativeSwisseph.default.swePhenoUt(tjdUt, ipl, iflag);
}

/** Returns [azimuth, trueAltitude, apparentAltitude]. */
function sweAzalt(tjdUt, calcFlag, geopos, atpress, attemp, xin) {
  return _NativeSwisseph.default.sweAzalt(tjdUt, calcFlag, geopos, atpress, attemp, xin);
}

/** Returns [longitude, latitude, distance]. */
function sweAzaltRev(tjdUt, calcFlag, geopos, xin) {
  return _NativeSwisseph.default.sweAzaltRev(tjdUt, calcFlag, geopos, xin);
}
function sweRiseTrans(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp) {
  return _NativeSwisseph.default.sweRiseTrans(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp);
}
function sweRiseTransTrueHor(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp, horhgt) {
  return _NativeSwisseph.default.sweRiseTransTrueHor(tjdUt, ipl, starname, epheflag, rsmi, geopos, atpress, attemp, horhgt);
}
function sweHouseName(hsys) {
  return _NativeSwisseph.default.sweHouseName(hsys);
}
function sweDateConversion(year, month, day, hour, calType) {
  return _NativeSwisseph.default.sweDateConversion(year, month, day, hour, calType);
}
function sweTimeEqu(tjdUt) {
  return _NativeSwisseph.default.sweTimeEqu(tjdUt);
}
function sweVersion() {
  return _NativeSwisseph.default.sweVersion();
}
function sweGetLibraryPath() {
  return _NativeSwisseph.default.sweGetLibraryPath();
}
function sweClose() {
  return _NativeSwisseph.default.sweClose();
}
function sweSetEphePath(path) {
  return _NativeSwisseph.default.sweSetEphePath(path);
}
function sweSetJplFile(fname) {
  return _NativeSwisseph.default.sweSetJplFile(fname);
}
function sweSetInterpolateNut(doInterpolate) {
  return _NativeSwisseph.default.sweSetInterpolateNut(doInterpolate);
}
function sweSetTidAcc(tacc) {
  return _NativeSwisseph.default.sweSetTidAcc(tacc);
}
function sweGetTidAcc() {
  return _NativeSwisseph.default.sweGetTidAcc();
}
function sweSetDeltaTUserdef(dt) {
  return _NativeSwisseph.default.sweSetDeltaTUserdef(dt);
}
function sweSetLapseRate(lapseRate) {
  return _NativeSwisseph.default.sweSetLapseRate(lapseRate);
}
function sweSetAstroModels(samod, iflag) {
  return _NativeSwisseph.default.sweSetAstroModels(samod, iflag);
}
function sweGetAstroModels(samod, iflag) {
  return _NativeSwisseph.default.sweGetAstroModels(samod, iflag);
}
function sweFixstarMag(star) {
  return _NativeSwisseph.default.sweFixstarMag(star);
}
function sweNodAps(tjdEt, ipl, iflag, method) {
  return _NativeSwisseph.default.sweNodAps(tjdEt, ipl, iflag, method);
}
function sweGauquelinSector(tUt, ipl, starname, iflag, imeth, geopos, atpress, attemp) {
  return _NativeSwisseph.default.sweGauquelinSector(tUt, ipl, starname, iflag, imeth, geopos, atpress, attemp);
}
function sweSolEclipseWhere(tjdUt, ifl) {
  return _NativeSwisseph.default.sweSolEclipseWhere(tjdUt, ifl);
}
function sweLunOccultWhere(tjdUt, ipl, starname, ifl) {
  return _NativeSwisseph.default.sweLunOccultWhere(tjdUt, ipl, starname, ifl);
}
function sweSolEclipseHow(tjdUt, ifl, geopos) {
  return _NativeSwisseph.default.sweSolEclipseHow(tjdUt, ifl, geopos);
}
function sweSolEclipseWhenLoc(tjdStart, ifl, geopos, backward) {
  return _NativeSwisseph.default.sweSolEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}
function sweLunOccultWhenLoc(tjdStart, ipl, starname, ifl, geopos, backward) {
  return _NativeSwisseph.default.sweLunOccultWhenLoc(tjdStart, ipl, starname, ifl, geopos, backward);
}
function sweSolEclipseWhenGlob(tjdStart, ifl, ifltype, backward) {
  return _NativeSwisseph.default.sweSolEclipseWhenGlob(tjdStart, ifl, ifltype, backward);
}
function sweLunOccultWhenGlob(tjdStart, ipl, starname, ifl, ifltype, backward) {
  return _NativeSwisseph.default.sweLunOccultWhenGlob(tjdStart, ipl, starname, ifl, ifltype, backward);
}
function sweLunEclipseHow(tjdUt, ifl, geopos) {
  return _NativeSwisseph.default.sweLunEclipseHow(tjdUt, ifl, geopos);
}
function sweLunEclipseWhen(tjdStart, ifl, ifltype, backward) {
  return _NativeSwisseph.default.sweLunEclipseWhen(tjdStart, ifl, ifltype, backward);
}
function sweLunEclipseWhenLoc(tjdStart, ifl, geopos, backward) {
  return _NativeSwisseph.default.sweLunEclipseWhenLoc(tjdStart, ifl, geopos, backward);
}
function sweGetOrbitalElements(tjdEt, ipl, iflag) {
  return _NativeSwisseph.default.sweGetOrbitalElements(tjdEt, ipl, iflag);
}
function sweOrbitMaxMinTrueDistance(tjdEt, ipl, iflag) {
  return _NativeSwisseph.default.sweOrbitMaxMinTrueDistance(tjdEt, ipl, iflag);
}
function sweHeliacalAngle(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, aziSun, aziMoon, altMoon) {
  return _NativeSwisseph.default.sweHeliacalAngle(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, aziSun, aziMoon, altMoon);
}
function sweTopoArcusVisionis(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, altObj, aziSun, aziMoon, altMoon) {
  return _NativeSwisseph.default.sweTopoArcusVisionis(tjdUt, dgeo, datm, dobs, helflag, mag, aziObj, altObj, aziSun, aziMoon, altMoon);
}
function sweDeltatEx(tjd, iflag) {
  return _NativeSwisseph.default.sweDeltatEx(tjd, iflag);
}
function sweLmtToLat(tjdLmt, geolon) {
  return _NativeSwisseph.default.sweLmtToLat(tjdLmt, geolon);
}
function sweLatToLmt(tjdLat, geolon) {
  return _NativeSwisseph.default.sweLatToLmt(tjdLat, geolon);
}
function sweSidtime0(tjdUt, eps, nut) {
  return _NativeSwisseph.default.sweSidtime0(tjdUt, eps, nut);
}
function sweCotransSp(longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed, eps) {
  return _NativeSwisseph.default.sweCotransSp(longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed, eps);
}
function sweRefrac(inalt, atpress, attemp, calcFlag) {
  return _NativeSwisseph.default.sweRefrac(inalt, atpress, attemp, calcFlag);
}
function sweRefracExtended(inalt, geoalt, atpress, attemp, lapseRate, calcFlag) {
  return _NativeSwisseph.default.sweRefracExtended(inalt, geoalt, atpress, attemp, lapseRate, calcFlag);
}
function sweDegnorm(x) {
  return _NativeSwisseph.default.sweDegnorm(x);
}
function sweRadnorm(x) {
  return _NativeSwisseph.default.sweRadnorm(x);
}
function sweRadMidp(x1, x0) {
  return _NativeSwisseph.default.sweRadMidp(x1, x0);
}
function sweDegMidp(x1, x0) {
  return _NativeSwisseph.default.sweDegMidp(x1, x0);
}
function sweSplitDeg(ddeg, roundflag) {
  return _NativeSwisseph.default.sweSplitDeg(ddeg, roundflag);
}
function sweCsnorm(p) {
  return _NativeSwisseph.default.sweCsnorm(p);
}
function sweDifcsn(p1, p2) {
  return _NativeSwisseph.default.sweDifcsn(p1, p2);
}
function sweDifdegn(p1, p2) {
  return _NativeSwisseph.default.sweDifdegn(p1, p2);
}
function sweDifcs2n(p1, p2) {
  return _NativeSwisseph.default.sweDifcs2n(p1, p2);
}
function sweDifdeg2n(p1, p2) {
  return _NativeSwisseph.default.sweDifdeg2n(p1, p2);
}
function sweDifrad2n(p1, p2) {
  return _NativeSwisseph.default.sweDifrad2n(p1, p2);
}
function sweCsroundsec(x) {
  return _NativeSwisseph.default.sweCsroundsec(x);
}
function sweD2l(x) {
  return _NativeSwisseph.default.sweD2l(x);
}
function sweDayOfWeek(jd) {
  return _NativeSwisseph.default.sweDayOfWeek(jd);
}
function sweCs2timestr(t, sep, suppressZero) {
  return _NativeSwisseph.default.sweCs2timestr(t, sep, suppressZero);
}
function sweCs2lonlatstr(t, pchar, mchar) {
  return _NativeSwisseph.default.sweCs2lonlatstr(t, pchar, mchar);
}
function sweCs2degstr(t) {
  return _NativeSwisseph.default.sweCs2degstr(t);
}

/** @internal Harmony-only resfile helper; not part of the documented public API. */
function getHarmonyResfilePath() {
  // @ts-ignore
  if (_reactNative.Platform.OS === 'harmony') {
    return _NativeSwisseph.default.getHarmonyResfilePath();
  }
  return '';
}
const Swisseph = exports.Swisseph = _Swisseph.default;
var _default = exports.default = {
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
  ..._Swisseph.default
};
//# sourceMappingURL=index.js.map