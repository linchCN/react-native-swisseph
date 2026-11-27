import type { TurboModule } from 'react-native';
import { TurboModuleRegistry } from 'react-native';

export interface EclipseWhereResult {
  retflag: number;
  error?: string;
  geopos: number[];
  attr: number[];
}

export interface EclipseHowResult {
  retflag: number;
  error?: string;
  attr: number[];
}

export interface EclipseWhenResult {
  retflag: number;
  error?: string;
  tret: number[];
}

export interface EclipseWhenLocResult extends EclipseWhenResult {
  attr: number[];
}

export interface NodApsResult {
  ascending: number[];
  descending: number[];
  perihelion: number[];
  aphelion: number[];
}

export interface OrbitalElements {
  semimajorAxis: number;
  eccentricity: number;
  inclination: number;
  ascendingNode: number;
  argumentOfPeriapsis: number;
  longitudeOfPeriapsis: number;
  meanAnomaly: number;
  trueAnomaly: number;
  eccentricAnomaly: number;
  meanLongitude: number;
  siderealPeriod: number;
  dailyMotion: number;
  tropicalPeriod: number;
  synodicPeriod: number;
  perihelionTime: number;
  perihelionDistance: number;
  aphelionDistance: number;
}

export interface OrbitDistanceResult {
  maxDistance: number;
  minDistance: number;
  trueDistance: number;
}

export interface CotransSpResult {
  longitude: number;
  latitude: number;
  distance: number;
  longitudeSpeed: number;
  latitudeSpeed: number;
  distanceSpeed: number;
}

export interface SplitDegResult {
  sign: number;
  degrees: number;
  minutes: number;
  seconds: number;
  secondFraction: number;
}

export interface Spec extends TurboModule {
  sweJulday(
    year: number,
    month: number,
    day: number,
    hour: number,
    gregflag: number
  ): number;

  sweDeltat(tjd: number): number;

  sweRevjul(
    julday: number,
    gregflag: number
  ): { year: number; month: number; day: number; hour: number };

  sweUtcTimeZone(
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
  };

  sweUtcToJd(
    year: number,
    month: number,
    day: number,
    hour: number,
    min: number,
    sec: number,
    gregflag: number
  ): { tjdEt: number; tjdUt: number };

  sweJdetToUtc(
    tjdEt: number,
    gregflag: number
  ): {
    year: number;
    month: number;
    day: number;
    hour: number;
    minute: number;
    second: number;
  };

  sweJdut1ToUtc(
    tjdUt: number,
    gregflag: number
  ): {
    year: number;
    month: number;
    day: number;
    hour: number;
    minute: number;
    second: number;
  };

  sweSetTopo(geolon: number, geolat: number, altitude: number): void;

  sweGetPlanetName(ipl: number): string;

  sweCalcUt(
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
  };

  sweCotrans(
    longitude: number,
    latitude: number,
    distance: number,
    eps: number
  ): { longitude: number; latitude: number; distance: number };

  sweCalc(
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
  };

  sweHouses(
    tjdUt: number,
    iflag: number,
    geolat: number,
    geolon: number,
    hsys: string
  ): { cusp: number[]; ascmc: number[] };

  sweHousesArmc(
    armc: number,
    geolat: number,
    eps: number,
    hsys: string
  ): { cusp: number[]; ascmc: number[] };

  sweHousePos(
    armc: number,
    geolat: number,
    eps: number,
    hsys: string,
    longitude: number,
    latitude: number
  ): number;

  sweSetSidMode(sidMode: number, t0: number, ayanT0: number): void;

  sweGetAyanamsaUt(tjdUt: number): number;

  sweSidtime(tjdUt: number): number;

  sweGetAyanamsa(tjdEt: number): number;

  sweFixstar(
    star: string,
    tjd: number,
    iflag: number
  ): {
    longitude: number;
    latitude: number;
    distance: number;
  };

  sweFixstarUt(
    star: string,
    tjdUt: number,
    iflag: number
  ): {
    longitude: number;
    latitude: number;
    distance: number;
  };

  sweHeliacalPhenoUt(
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
  };

  sweHeliacalUt(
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
  };

  sweVisLimitMag(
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
  };

  sweNodApsUt(
    tjdUt: number,
    ipl: number,
    iflag: number,
    method: number
  ): {
    ascending: number[];
    descending: number[];
    perihelion: number[];
    aphelion: number[];
  };

  sweHousesEx(
    tjdUt: number,
    iflag: number,
    geolat: number,
    geolon: number,
    hsys: string
  ): { cusp: number[]; ascmc: number[] };

  sweHousesEx2(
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
  };

  sweHousesArmcEx2(
    armc: number,
    geolat: number,
    eps: number,
    hsys: string
  ): {
    cusp: number[];
    ascmc: number[];
    cuspSpeed: number[];
    ascmcSpeed: number[];
  };

  sweGetAyanamsaEx(tjdEt: number, iflag: number): number;

  sweGetAyanamsaExUt(tjdUt: number, iflag: number): number;

  sweGetAyanamsaName(sidMode: number): string;

  sweFixstar2(
    star: string,
    tjd: number,
    iflag: number
  ): { longitude: number; latitude: number; distance: number };

  sweFixstar2Ut(
    star: string,
    tjdUt: number,
    iflag: number
  ): { longitude: number; latitude: number; distance: number };

  sweFixstar2Mag(star: string): number;

  swePheno(tjd: number, ipl: number, iflag: number): number[];

  swePhenoUt(tjdUt: number, ipl: number, iflag: number): number[];

  sweAzalt(
    tjdUt: number,
    calcFlag: number,
    geopos: number[],
    atpress: number,
    attemp: number,
    xin: number[]
  ): number[];

  sweAzaltRev(
    tjdUt: number,
    calcFlag: number,
    geopos: number[],
    xin: number[]
  ): number[];

  sweRiseTrans(
    tjdUt: number,
    ipl: number,
    starname: string,
    epheflag: number,
    rsmi: number,
    geopos: number[],
    atpress: number,
    attemp: number
  ): { tret: number; retflag: number };

  sweRiseTransTrueHor(
    tjdUt: number,
    ipl: number,
    starname: string,
    epheflag: number,
    rsmi: number,
    geopos: number[],
    atpress: number,
    attemp: number,
    horhgt: number
  ): { tret: number; retflag: number };

  sweHouseName(hsys: number): string;

  sweDateConversion(
    year: number,
    month: number,
    day: number,
    hour: number,
    calType: string
  ): number;

  sweTimeEqu(tjdUt: number): number;

  sweVersion(): string;

  sweGetLibraryPath(): string;

  sweClose(): void;

  sweSetEphePath(path: string): void;

  sweSetJplFile(fname: string): void;

  sweSetInterpolateNut(doInterpolate: boolean): void;

  sweSetTidAcc(tacc: number): void;

  sweGetTidAcc(): number;

  sweSetDeltaTUserdef(dt: number): void;

  sweSetLapseRate(lapseRate: number): void;

  sweSetAstroModels(samod: string, iflag: number): void;

  sweGetAstroModels(samod: string, iflag: number): string;

  sweFixstarMag(star: string): number;

  sweNodAps(
    tjdEt: number,
    ipl: number,
    iflag: number,
    method: number
  ): NodApsResult;

  sweGauquelinSector(
    tUt: number,
    ipl: number,
    starname: string,
    iflag: number,
    imeth: number,
    geopos: number[],
    atpress: number,
    attemp: number
  ): number;

  sweSolEclipseWhere(tjdUt: number, ifl: number): EclipseWhereResult;

  sweLunOccultWhere(
    tjdUt: number,
    ipl: number,
    starname: string,
    ifl: number
  ): EclipseWhereResult;

  sweSolEclipseHow(
    tjdUt: number,
    ifl: number,
    geopos: number[]
  ): EclipseHowResult;

  sweSolEclipseWhenLoc(
    tjdStart: number,
    ifl: number,
    geopos: number[],
    backward: number
  ): EclipseWhenLocResult;

  sweLunOccultWhenLoc(
    tjdStart: number,
    ipl: number,
    starname: string,
    ifl: number,
    geopos: number[],
    backward: number
  ): EclipseWhenLocResult;

  sweSolEclipseWhenGlob(
    tjdStart: number,
    ifl: number,
    ifltype: number,
    backward: number
  ): EclipseWhenResult;

  sweLunOccultWhenGlob(
    tjdStart: number,
    ipl: number,
    starname: string,
    ifl: number,
    ifltype: number,
    backward: number
  ): EclipseWhenResult;

  sweLunEclipseHow(
    tjdUt: number,
    ifl: number,
    geopos: number[]
  ): EclipseHowResult;

  sweLunEclipseWhen(
    tjdStart: number,
    ifl: number,
    ifltype: number,
    backward: number
  ): EclipseWhenResult;

  sweLunEclipseWhenLoc(
    tjdStart: number,
    ifl: number,
    geopos: number[],
    backward: number
  ): EclipseWhenLocResult;

  sweGetOrbitalElements(
    tjdEt: number,
    ipl: number,
    iflag: number
  ): OrbitalElements;

  sweOrbitMaxMinTrueDistance(
    tjdEt: number,
    ipl: number,
    iflag: number
  ): OrbitDistanceResult;

  sweHeliacalAngle(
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
  ): number[];

  sweTopoArcusVisionis(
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
  ): number;

  sweDeltatEx(tjd: number, iflag: number): number;

  sweLmtToLat(tjdLmt: number, geolon: number): number;

  sweLatToLmt(tjdLat: number, geolon: number): number;

  sweSidtime0(tjdUt: number, eps: number, nut: number): number;

  sweCotransSp(
    longitude: number,
    latitude: number,
    distance: number,
    longitudeSpeed: number,
    latitudeSpeed: number,
    distanceSpeed: number,
    eps: number
  ): CotransSpResult;

  sweRefrac(
    inalt: number,
    atpress: number,
    attemp: number,
    calcFlag: number
  ): number;

  sweRefracExtended(
    inalt: number,
    geoalt: number,
    atpress: number,
    attemp: number,
    lapseRate: number,
    calcFlag: number
  ): number[];

  sweDegnorm(x: number): number;

  sweRadnorm(x: number): number;

  sweRadMidp(x1: number, x0: number): number;

  sweDegMidp(x1: number, x0: number): number;

  sweSplitDeg(ddeg: number, roundflag: number): SplitDegResult;

  sweCsnorm(p: number): number;

  sweDifcsn(p1: number, p2: number): number;

  sweDifdegn(p1: number, p2: number): number;

  sweDifcs2n(p1: number, p2: number): number;

  sweDifdeg2n(p1: number, p2: number): number;

  sweDifrad2n(p1: number, p2: number): number;

  sweCsroundsec(x: number): number;

  sweD2l(x: number): number;

  sweDayOfWeek(jd: number): number;

  sweCs2timestr(t: number, sep: number, suppressZero: boolean): string;

  sweCs2lonlatstr(t: number, pchar: string, mchar: string): string;

  sweCs2degstr(t: number): string;

  getHarmonyResfilePath(): string;
}

export default TurboModuleRegistry.getEnforcing<Spec>('Swisseph');
