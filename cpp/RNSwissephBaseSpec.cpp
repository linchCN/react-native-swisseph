#include "RNSwissephBaseSpec.h"

#include <stdexcept>

namespace facebook {
namespace react {

std::string g_ephemerisPath;

void setGlobalEphemerisPath(const std::string &path) {
    g_ephemerisPath = path;
    swisseph::swe_set_ephe_path(g_ephemerisPath.c_str());
}

std::string getGlobalEphemerisPath() { return g_ephemerisPath; }

facebook::jsi::Object mapToJsiObject(facebook::jsi::Runtime &runtime, const std::map<std::string, double> &map) {
  facebook::jsi::Object result(runtime);
  for (const auto &[key, value] : map) {
    result.setProperty(runtime, key.c_str(), facebook::jsi::Value(value));
  }
  return result;
}

facebook::jsi::Object mapVectorToJsiObject(facebook::jsi::Runtime &runtime,
                                           const std::map<std::string, std::vector<double>> &map) {
  facebook::jsi::Object result(runtime);
  for (const auto &[key, value] : map) {
    facebook::jsi::Array jsiArray(runtime, value.size());
    for (size_t i = 0; i < value.size(); ++i) {
      jsiArray.setValueAtIndex(runtime, i, value[i]);
    }
    // 将 JSI 数组设置为对象的属性
    result.setProperty(runtime, key.c_str(), std::move(jsiArray));
  }
  return result;
}

facebook::jsi::Value vectorToJsiArray(facebook::jsi::Runtime &runtime, const std::vector<double> &values) {
  facebook::jsi::Array result(runtime, values.size());
  for (size_t i = 0; i < values.size(); ++i) {
    result.setValueAtIndex(runtime, i, values[i]);
  }
  return facebook::jsi::Value(std::move(result));
}

void printStackTrace(facebook::jsi::Runtime &rt, std::exception &e) {
  std::cerr << "Caught an exception: " << e.what() << std::endl;
  throw facebook::jsi::JSError(rt, e.what());
}


std::vector<double> jsiArrayToVector(facebook::jsi::Runtime &rt, const facebook::jsi::Value &value) {
  std::vector<double> result;
  if (value.isObject() && value.asObject(rt).isArray(rt)) {
    auto array = value.asObject(rt).asArray(rt);
    size_t size = array.size(rt);
    result.reserve(size);
    for (size_t i = 0; i < size; i++) {
        result.push_back(array.getValueAtIndex(rt, i).asNumber());
    }
  } else {
    throw facebook::jsi::JSError(rt, "Expected an array of numbers");
  }
  return result;
}


static facebook::jsi::Value stringToJsiValue(facebook::jsi::Runtime &rt, const std::string &value) {
  return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, value));
}

static facebook::jsi::Value eclipseWhereToJsi(facebook::jsi::Runtime &rt, const swisseph::EclipseWhereResult &result) {
  facebook::jsi::Object obj(rt);
  obj.setProperty(rt, "retflag", static_cast<double>(result.retflag));
  obj.setProperty(rt, "error", stringToJsiValue(rt, result.error));
  obj.setProperty(rt, "geopos", vectorToJsiArray(rt, result.geopos));
  obj.setProperty(rt, "attr", vectorToJsiArray(rt, result.attr));
  return facebook::jsi::Value(std::move(obj));
}

static facebook::jsi::Value eclipseHowToJsi(facebook::jsi::Runtime &rt, const swisseph::EclipseHowResult &result) {
  facebook::jsi::Object obj(rt);
  obj.setProperty(rt, "retflag", static_cast<double>(result.retflag));
  obj.setProperty(rt, "error", stringToJsiValue(rt, result.error));
  obj.setProperty(rt, "attr", vectorToJsiArray(rt, result.attr));
  return facebook::jsi::Value(std::move(obj));
}

static facebook::jsi::Value eclipseWhenToJsi(facebook::jsi::Runtime &rt, const swisseph::EclipseWhenResult &result) {
  facebook::jsi::Object obj(rt);
  obj.setProperty(rt, "retflag", static_cast<double>(result.retflag));
  obj.setProperty(rt, "error", stringToJsiValue(rt, result.error));
  obj.setProperty(rt, "tret", vectorToJsiArray(rt, result.tret));
  return facebook::jsi::Value(std::move(obj));
}

static facebook::jsi::Value eclipseWhenLocToJsi(facebook::jsi::Runtime &rt, const swisseph::EclipseWhenLocResult &result) {
  facebook::jsi::Object obj(rt);
  obj.setProperty(rt, "retflag", static_cast<double>(result.retflag));
  obj.setProperty(rt, "error", stringToJsiValue(rt, result.error));
  obj.setProperty(rt, "tret", vectorToJsiArray(rt, result.tret));
  obj.setProperty(rt, "attr", vectorToJsiArray(rt, result.attr));
  return facebook::jsi::Value(std::move(obj));
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweJulday(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 5u) {
      throw std::runtime_error("sweJulday expects 5 argument(s).");
    }
    int year = args[0].getNumber();
    int month = args[1].getNumber();
    int day = args[2].getNumber();
    double hour = args[3].getNumber();
    int gregflag = args[4].getNumber();
    double result = swisseph::swe_julday(year, month, day, hour, gregflag);
    return facebook::jsi::Value(result);
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  try {

  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDeltat(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweDeltat expects 1 argument(s).");
    }
    double tjd = args[0].getNumber();
    double result = swisseph::swe_deltat(tjd);
    return facebook::jsi::Value(result);
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRevjul(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweRevjul expects 2 argument(s).");
    }
    double julday = args[0].getNumber();
    int gregflag = args[1].getNumber();
    auto result = swisseph::swe_revjul(julday, gregflag);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    obj.setProperty(rt, "year", std::get<0>(result));
    obj.setProperty(rt, "month", std::get<1>(result));
    obj.setProperty(rt, "day", std::get<2>(result));
    obj.setProperty(rt, "hour", std::get<3>(result));
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweUtcTimeZone(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 7u) {
      throw std::runtime_error("sweUtcTimeZone expects 7 argument(s).");
    }
    int iyear = args[0].getNumber();
    int imonth = args[1].getNumber();
    int iday = args[2].getNumber();
    int ihour = args[3].getNumber();
    int imin = args[4].getNumber();
    double isec = args[5].getNumber();
    double timezone = args[6].getNumber();
    auto result = swisseph::swe_utc_time_zone(iyear, imonth, iday, ihour, imin, isec, timezone);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    obj.setProperty(rt, "year", std::get<0>(result));
    obj.setProperty(rt, "month", std::get<1>(result));
    obj.setProperty(rt, "day", std::get<2>(result));
    obj.setProperty(rt, "hour", std::get<3>(result));
    obj.setProperty(rt, "minute", std::get<4>(result));
    obj.setProperty(rt, "second", std::get<5>(result));
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweUtcToJd(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 7u) {
      throw std::runtime_error("sweUtcToJd expects 7 argument(s).");
    }
    int year = args[0].getNumber();
    int month = args[1].getNumber();
    int day = args[2].getNumber();
    int hour = args[3].getNumber();
    int min = args[4].getNumber();
    double sec = args[5].getNumber();
    int gregflag = args[6].getNumber();
    auto result = swisseph::swe_utc_to_jd(year, month, day, hour, min, sec, gregflag);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    obj.setProperty(rt, "tjdEt", result["tjd_et"]);
    obj.setProperty(rt, "tjdUt", result["tjd_ut"]);
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweJdetToUtc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweJdetToUtc expects 2 argument(s).");
    }
    double tjd_et = args[0].getNumber();
    int gregflag = args[1].getNumber();
    auto result = swisseph::swe_jdet_to_utc(tjd_et, gregflag);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    obj.setProperty(rt, "year", std::get<0>(result));
    obj.setProperty(rt, "month", std::get<1>(result));
    obj.setProperty(rt, "day", std::get<2>(result));
    obj.setProperty(rt, "hour", std::get<3>(result));
    obj.setProperty(rt, "minute", std::get<4>(result));
    obj.setProperty(rt, "second", std::get<5>(result));
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweJdut1ToUtc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweJdut1ToUtc expects 2 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    int gregflag = args[1].getNumber();
    auto result = swisseph::swe_jdut1_to_utc(tjd_ut, gregflag);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    obj.setProperty(rt, "year", std::get<0>(result));
    obj.setProperty(rt, "month", std::get<1>(result));
    obj.setProperty(rt, "day", std::get<2>(result));
    obj.setProperty(rt, "hour", std::get<3>(result));
    obj.setProperty(rt, "minute", std::get<4>(result));
    obj.setProperty(rt, "second", std::get<5>(result));
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetTopo(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweSetTopo expects 3 argument(s).");
    }
    double geolon = args[0].getNumber();
    double geolat = args[1].getNumber();
    double altitude = args[2].getNumber();
    swisseph::swe_set_topo(geolon, geolat, altitude);
    return facebook::jsi::Value::undefined();
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetPlanetName(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweGetPlanetName expects 1 argument(s).");
    }
    int ipl = args[0].getNumber();
    std::string result = swisseph::swe_get_planet_name(ipl);
    return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCalcUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweCalcUt expects 3 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    int ipl = args[1].getNumber();
    int iflag = args[2].getNumber();
    if (swisseph::getPath().empty() && !getGlobalEphemerisPath().empty()) {
        swisseph::swe_set_ephe_path(getGlobalEphemerisPath().c_str());
    }
    auto result = swisseph::swe_calc_ut(tjd_ut, ipl, iflag);
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCotrans(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweCotrans expects 4 argument(s).");
    }
    double longitude = args[0].getNumber();
    double latitude = args[1].getNumber();
    double distance = args[2].getNumber();
    double eps = args[3].getNumber();
    auto result = swisseph::swe_cotrans(longitude, latitude, distance, eps);
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCalc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweCalc expects 3 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    int ipl = args[1].getNumber();
    int iflag = args[2].getNumber();
    auto result = swisseph::swe_calc(tjd_ut, ipl, iflag);
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHouses(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 5u) {
      throw std::runtime_error("sweHouses expects 5 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    int32_t iflag = args[1].getNumber();
    double geolat = args[2].getNumber();
    double geolon = args[3].getNumber();
    std::string hsys = args[4].getString(rt).utf8(rt);
    auto result = swisseph::swe_houses(tjd_ut, iflag, geolat, geolon, hsys);
    return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHousesArmc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweHousesArmc expects 4 argument(s).");
    }
     double armc = args[0].getNumber();
     double geolat = args[1].getNumber();
     double eps = args[2].getNumber();
     std::string hsys = args[3].getString(rt).utf8(rt);
     auto result = swisseph::swe_houses_armc(armc, geolat, eps, hsys);
     return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweNodApsUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweNodApsUt expects 4 argument(s).");
    }
     double tjd_ut = args[0].getNumber();
     int32_t ipl = args[1].getNumber();
     int32_t iflag = args[2].getNumber();
     int32_t method = args[3].getNumber();
     auto result = swisseph::swe_nod_aps_ut(tjd_ut, ipl, iflag, method);
     return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHousePos(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweHousePos expects 6 argument(s).");
    }
    double armc = args[0].getNumber();
    double geolat = args[1].getNumber();
    double eps = args[2].getNumber();
    std::string hsys = args[3].getString(rt).utf8(rt);
    double longitude = args[4].getNumber();
    double latitude = args[5].getNumber();
    return facebook::jsi::Value(swisseph::swe_house_pos(armc, geolat, eps, hsys, longitude, latitude));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetSidMode(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweSetSidMode expects 3 argument(s).");
    }
    int32_t sid_mode = args[0].getNumber();
    double t0 = args[1].getNumber();
    double ayan_t0 = args[2].getNumber();
    swisseph::swe_set_sid_mode(sid_mode, t0, ayan_t0);
    return facebook::jsi::Value::undefined();
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweGetAyanamsaUt expects 1 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    double ayanamsa = swisseph::swe_get_ayanamsa_ut(tjd_ut);
    return facebook::jsi::Value(ayanamsa);
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSidtime(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSidtime expects 1 argument(s).");
    }
    double tjd_ut = args[0].getNumber();
    double sidtime = swisseph::swe_sidtime(tjd_ut);
    return facebook::jsi::Value(sidtime);
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsa(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweGetAyanamsa expects 1 argument(s).");
    }
    double tjd = args[0].getNumber();
    double ayanamsa = swisseph::swe_get_ayanamsa(tjd);
    return facebook::jsi::Value(ayanamsa);
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstar(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweFixstar expects 3 argument(s).");
    }
    std::string star = args[0].getString(rt).utf8(rt);
    double tjd = args[1].getNumber();
    int iflag = args[2].getNumber();
    auto result = swisseph::swe_fixstar(star, tjd, iflag);
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstarUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweFixstarUt expects 3 argument(s).");
    }
    std::string star = args[0].getString(rt).utf8(rt);
    double tjd_ut = args[1].getNumber();
    int iflag = args[2].getNumber();
    auto result = swisseph::swe_fixstar_ut(star, tjd_ut, iflag);
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) {
      printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHeliacalPhenoUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 7u) {
      throw std::runtime_error("sweHeliacalPhenoUt expects 7 argument(s).");
    }
    double a0 = args[0].getNumber();
    std::vector<double> a1 = jsiArrayToVector(rt, args[1]);
    std::vector<double> a2 = jsiArrayToVector(rt, args[2]);
    std::vector<double> a3 = jsiArrayToVector(rt, args[3]);
    std::string a4 = args[4].getString(rt).utf8(rt);
    int a5 = args[5].getNumber();
    int a6 = args[6].getNumber();
    auto result = swisseph::swe_heliacal_pheno_ut(a0, a1, a2, a3, a4, a5, a6);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    if (result.retflag < 0) {
      obj.setProperty(rt, "error", stringToJsiValue(rt, result.error));
      return facebook::jsi::Value(std::move(obj));
    }
    std::vector<std::string> keys = {"tcAltitude", "tcApparentAltitude", "gcAltitude", "azimuth", "tcSunAltitude", "sunAzimuth", "tcActualVisibleArc", "gcActualVisibleArc", "objectToSunAzimuth", "objectToSunLongitude", "extinction", "tcMinVisibleArc", "firstVisible", "bestVisible", "endVisible", "yallopBestVisible", "moonCresentWidth", "yallopValue", "yallopCriterion", "parallax", "magnitude", "rise", "riseSet", "riseObjectToSun", "visibleDuration", "moonCresetLength", "elong", "illumination", "kOZ", "ka", "ksumm"};
    for (size_t i = 0; i < keys.size() && i < result.values.size(); ++i) {
      obj.setProperty(rt, keys[i].c_str(), result.values[i]);
    }
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
    printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}
static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHeliacalUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 7u) {
      throw std::runtime_error("sweHeliacalUt expects 7 argument(s).");
    }
    double a0 = args[0].getNumber();
    std::vector<double> a1 = jsiArrayToVector(rt, args[1]);
    std::vector<double> a2 = jsiArrayToVector(rt, args[2]);
    std::vector<double> a3 = jsiArrayToVector(rt, args[3]);
    std::string a4 = args[4].getString(rt).utf8(rt);
    int a5 = args[5].getNumber();
    int a6 = args[6].getNumber();
    auto result = swisseph::swe_heliacal_ut(a0, a1, a2, a3, a4, a5, a6);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    if (result.retflag < 0) {
      obj.setProperty(rt, "error", facebook::jsi::Value(true));
      obj.setProperty(rt, "errorCode", facebook::jsi::Value(static_cast<double>(result.retflag)));
      return facebook::jsi::Value(std::move(obj));
    }
    std::vector<std::string> keys = {"startVisible", "bestVisible", "endVisible"};
    for (size_t i = 0; i < keys.size() && i < result.tret.size(); ++i) {
      obj.setProperty(rt, keys[i].c_str(), result.tret[i]);
    }
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
    printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}
static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweVisLimitMag(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweVisLimitMag expects 6 argument(s).");
    }
    double a0 = args[0].getNumber();
    std::vector<double> a1 = jsiArrayToVector(rt, args[1]);
    std::vector<double> a2 = jsiArrayToVector(rt, args[2]);
    std::vector<double> a3 = jsiArrayToVector(rt, args[3]);
    std::string a4 = args[4].getString(rt).utf8(rt);
    int a5 = args[5].getNumber();
    auto result = swisseph::swe_vis_limit_mag(a0, a1, a2, a3, a4, a5);
    facebook::jsi::Object obj = facebook::jsi::Object(rt);
    if (result.retflag < 0) {
      obj.setProperty(rt, "error", facebook::jsi::Value(true));
      obj.setProperty(rt, "errorCode", facebook::jsi::Value(static_cast<double>(result.retflag)));
      return facebook::jsi::Value(std::move(obj));
    }
    std::vector<std::string> keys = {"vissualMagnitudeLimit", "AltO", "AziO", "AltS", "AziS", "AltM", "AziM"};
    for (size_t i = 0; i < keys.size() && i < result.values.size(); ++i) {
      obj.setProperty(rt, keys[i].c_str(), result.values[i]);
    }
    return facebook::jsi::Value(std::move(obj));
  } catch (std::exception &e) {
    printStackTrace(rt, e);
  }
  return facebook::jsi::Value::undefined();
}


static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHousesEx(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 5u) {
      throw std::runtime_error("sweHousesEx expects 5 argument(s).");
    }
    auto result = swisseph::swe_houses_ex(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber(), args[4].getString(rt).utf8(rt));
    return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHousesEx2(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 5u) {
      throw std::runtime_error("sweHousesEx2 expects 5 argument(s).");
    }
    auto result = swisseph::swe_houses_ex2(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber(), args[4].getString(rt).utf8(rt));
    return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHousesArmcEx2(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweHousesArmcEx2 expects 4 argument(s).");
    }
    auto result = swisseph::swe_houses_armc_ex2(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getString(rt).utf8(rt));
    return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaEx(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweGetAyanamsaEx expects 2 argument(s).");
    }
    return facebook::jsi::Value(swisseph::swe_get_ayanamsa_ex(args[0].getNumber(), args[1].getNumber()));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaExUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweGetAyanamsaExUt expects 2 argument(s).");
    }
    return facebook::jsi::Value(swisseph::swe_get_ayanamsa_ex_ut(args[0].getNumber(), args[1].getNumber()));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaName(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweGetAyanamsaName expects 1 argument(s).");
    }
    auto result = swisseph::swe_get_ayanamsa_name(args[0].getNumber());
    return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstar2(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweFixstar2 expects 3 argument(s).");
    }
    auto result = swisseph::swe_fixstar2(args[0].getString(rt).utf8(rt), args[1].getNumber(), args[2].getNumber());
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstar2Ut(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweFixstar2Ut expects 3 argument(s).");
    }
    auto result = swisseph::swe_fixstar2_ut(args[0].getString(rt).utf8(rt), args[1].getNumber(), args[2].getNumber());
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstar2Mag(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweFixstar2Mag expects 1 argument(s).");
    }
    return facebook::jsi::Value(swisseph::swe_fixstar2_mag(args[0].getString(rt).utf8(rt)));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_swePheno(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("swePheno expects 3 argument(s).");
    }
    return vectorToJsiArray(rt, swisseph::swe_pheno(args[0].getNumber(), args[1].getNumber(), args[2].getNumber()));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_swePhenoUt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("swePhenoUt expects 3 argument(s).");
    }
    return vectorToJsiArray(rt, swisseph::swe_pheno_ut(args[0].getNumber(), args[1].getNumber(), args[2].getNumber()));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweAzalt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweAzalt expects 6 argument(s).");
    }
    return vectorToJsiArray(rt, swisseph::swe_azalt(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]), args[3].getNumber(), args[4].getNumber(), jsiArrayToVector(rt, args[5])));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweAzaltRev(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweAzaltRev expects 4 argument(s).");
    }
    return vectorToJsiArray(rt, swisseph::swe_azalt_rev(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]), jsiArrayToVector(rt, args[3])));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRiseTrans(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 8u) {
      throw std::runtime_error("sweRiseTrans expects 8 argument(s).");
    }
    auto result = swisseph::swe_rise_trans(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber(), args[4].getNumber(), jsiArrayToVector(rt, args[5]), args[6].getNumber(), args[7].getNumber());
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRiseTransTrueHor(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 9u) {
      throw std::runtime_error("sweRiseTransTrueHor expects 9 argument(s).");
    }
    auto result = swisseph::swe_rise_trans_true_hor(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber(), args[4].getNumber(), jsiArrayToVector(rt, args[5]), args[6].getNumber(), args[7].getNumber(), args[8].getNumber());
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHouseName(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweHouseName expects 1 argument(s).");
    }
    auto result = swisseph::swe_house_name(args[0].getNumber());
    return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDateConversion(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 5u) {
      throw std::runtime_error("sweDateConversion expects 5 argument(s).");
    }
    return facebook::jsi::Value(swisseph::swe_date_conversion(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber(), args[4].getString(rt).utf8(rt)));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweTimeEqu(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweTimeEqu expects 1 argument(s).");
    }
    return facebook::jsi::Value(swisseph::swe_time_equ(args[0].getNumber()));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweVersion(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    auto result = swisseph::swe_version();
    return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetLibraryPath(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    auto result = swisseph::swe_get_library_path();
    return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweClose(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try { swisseph::swe_close(); g_ephemerisPath.clear(); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetEphePath(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetEphePath expects 1 argument(s).");
    } setGlobalEphemerisPath(args[0].getString(rt).utf8(rt)); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetJplFile(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetJplFile expects 1 argument(s).");
    } swisseph::swe_set_jpl_file(args[0].getString(rt).utf8(rt)); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetInterpolateNut(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetInterpolateNut expects 1 argument(s).");
    } swisseph::swe_set_interpolate_nut(args[0].getBool()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetTidAcc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetTidAcc expects 1 argument(s).");
    } swisseph::swe_set_tid_acc(args[0].getNumber()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetTidAcc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try { return facebook::jsi::Value(swisseph::swe_get_tid_acc()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetDeltaTUserdef(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetDeltaTUserdef expects 1 argument(s).");
    } swisseph::swe_set_delta_t_userdef(args[0].getNumber()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetLapseRate(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweSetLapseRate expects 1 argument(s).");
    } swisseph::swe_set_lapse_rate(args[0].getNumber()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSetAstroModels(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweSetAstroModels expects 2 argument(s).");
    } swisseph::swe_set_astro_models(args[0].getString(rt).utf8(rt), args[1].getNumber()); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetAstroModels(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweGetAstroModels expects 2 argument(s).");
    } return stringToJsiValue(rt, swisseph::swe_get_astro_models(args[0].getString(rt).utf8(rt), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweFixstarMag(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweFixstarMag expects 1 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_fixstar_mag(args[0].getString(rt).utf8(rt))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweNodAps(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweNodAps expects 4 argument(s).");
    }
    auto result = swisseph::swe_nod_aps(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber());
    return facebook::jsi::Value(mapVectorToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGauquelinSector(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 8u) {
      throw std::runtime_error("sweGauquelinSector expects 8 argument(s).");
    }
    auto result = swisseph::swe_gauquelin_sector(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber(), args[4].getNumber(), jsiArrayToVector(rt, args[5]), args[6].getNumber(), args[7].getNumber());
    return facebook::jsi::Value(result);
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}


static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhere(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweSolEclipseWhere expects 2 argument(s).");
    } return eclipseWhereToJsi(rt, swisseph::swe_sol_eclipse_where(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhere(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweLunOccultWhere expects 4 argument(s).");
    } return eclipseWhereToJsi(rt, swisseph::swe_lun_occult_where(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSolEclipseHow(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweSolEclipseHow expects 3 argument(s).");
    } return eclipseHowToJsi(rt, swisseph::swe_sol_eclipse_how(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhenLoc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweSolEclipseWhenLoc expects 4 argument(s).");
    } return eclipseWhenLocToJsi(rt, swisseph::swe_sol_eclipse_when_loc(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhenLoc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweLunOccultWhenLoc expects 6 argument(s).");
    } return eclipseWhenLocToJsi(rt, swisseph::swe_lun_occult_when_loc(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber(), jsiArrayToVector(rt, args[4]), args[5].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhenGlob(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweSolEclipseWhenGlob expects 4 argument(s).");
    } return eclipseWhenToJsi(rt, swisseph::swe_sol_eclipse_when_glob(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhenGlob(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweLunOccultWhenGlob expects 6 argument(s).");
    } return eclipseWhenToJsi(rt, swisseph::swe_lun_occult_when_glob(args[0].getNumber(), args[1].getNumber(), args[2].getString(rt).utf8(rt), args[3].getNumber(), args[4].getNumber(), args[5].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunEclipseHow(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweLunEclipseHow expects 3 argument(s).");
    } return eclipseHowToJsi(rt, swisseph::swe_lun_eclipse_how(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunEclipseWhen(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweLunEclipseWhen expects 4 argument(s).");
    } return eclipseWhenToJsi(rt, swisseph::swe_lun_eclipse_when(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLunEclipseWhenLoc(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweLunEclipseWhenLoc expects 4 argument(s).");
    } return eclipseWhenLocToJsi(rt, swisseph::swe_lun_eclipse_when_loc(args[0].getNumber(), args[1].getNumber(), jsiArrayToVector(rt, args[2]), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}


static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweGetOrbitalElements(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweGetOrbitalElements expects 3 argument(s).");
    } return facebook::jsi::Value(mapToJsiObject(rt, swisseph::swe_get_orbital_elements(args[0].getNumber(), args[1].getNumber(), args[2].getNumber()))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweOrbitMaxMinTrueDistance(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweOrbitMaxMinTrueDistance expects 3 argument(s).");
    } return facebook::jsi::Value(mapToJsiObject(rt, swisseph::swe_orbit_max_min_true_distance(args[0].getNumber(), args[1].getNumber(), args[2].getNumber()))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweHeliacalAngle(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 10u) {
      throw std::runtime_error("sweHeliacalAngle expects 10 argument(s).");
    }
    auto result = swisseph::swe_heliacal_angle(args[0].getNumber(), jsiArrayToVector(rt, args[1]), jsiArrayToVector(rt, args[2]), jsiArrayToVector(rt, args[3]), args[4].getNumber(), args[5].getNumber(), args[6].getNumber(), args[7].getNumber(), args[8].getNumber(), args[9].getNumber());
    return vectorToJsiArray(rt, result);
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweTopoArcusVisionis(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 11u) {
      throw std::runtime_error("sweTopoArcusVisionis expects 11 argument(s).");
    }
    auto result = swisseph::swe_topo_arcus_visionis(args[0].getNumber(), jsiArrayToVector(rt, args[1]), jsiArrayToVector(rt, args[2]), jsiArrayToVector(rt, args[3]), args[4].getNumber(), args[5].getNumber(), args[6].getNumber(), args[7].getNumber(), args[8].getNumber(), args[9].getNumber(), args[10].getNumber());
    return facebook::jsi::Value(result);
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDeltatEx(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDeltatEx expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_deltat_ex(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLmtToLat(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweLmtToLat expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_lmt_to_lat(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweLatToLmt(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweLatToLmt expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_lat_to_lmt(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSidtime0(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweSidtime0 expects 3 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_sidtime0(args[0].getNumber(), args[1].getNumber(), args[2].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCotransSp(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 7u) {
      throw std::runtime_error("sweCotransSp expects 7 argument(s).");
    }
    auto result = swisseph::swe_cotrans_sp(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber(), args[4].getNumber(), args[5].getNumber(), args[6].getNumber());
    return facebook::jsi::Value(mapToJsiObject(rt, result));
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRefrac(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 4u) {
      throw std::runtime_error("sweRefrac expects 4 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_refrac(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRefracExtended(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 6u) {
      throw std::runtime_error("sweRefracExtended expects 6 argument(s).");
    }
    auto result = swisseph::swe_refrac_extended(args[0].getNumber(), args[1].getNumber(), args[2].getNumber(), args[3].getNumber(), args[4].getNumber(), args[5].getNumber());
    return vectorToJsiArray(rt, result);
  } catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}


static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDegnorm(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweDegnorm expects 1 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_degnorm(args[0].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRadnorm(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweRadnorm expects 1 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_radnorm(args[0].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweRadMidp(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweRadMidp expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_rad_midp(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDegMidp(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDegMidp expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_deg_midp(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweSplitDeg(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweSplitDeg expects 2 argument(s).");
    } return facebook::jsi::Value(mapToJsiObject(rt, swisseph::swe_split_deg(args[0].getNumber(), args[1].getNumber()))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCsnorm(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweCsnorm expects 1 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_csnorm(args[0].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDifcsn(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDifcsn expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_difcsn(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDifdegn(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDifdegn expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_difdegn(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDifcs2n(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDifcs2n expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_difcs2n(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDifdeg2n(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDifdeg2n expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_difdeg2n(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDifrad2n(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 2u) {
      throw std::runtime_error("sweDifrad2n expects 2 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_difrad2n(args[0].getNumber(), args[1].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCsroundsec(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweCsroundsec expects 1 argument(s).");
    } return facebook::jsi::Value(swisseph::swe_csroundsec(args[0].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweD2l(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweD2l expects 1 argument(s).");
    } return facebook::jsi::Value(static_cast<double>(swisseph::swe_d2l(args[0].getNumber()))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweDayOfWeek(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweDayOfWeek expects 1 argument(s).");
    } return facebook::jsi::Value(static_cast<double>(swisseph::swe_day_of_week(args[0].getNumber()))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCs2timestr(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweCs2timestr expects 3 argument(s).");
    } return stringToJsiValue(rt, swisseph::swe_cs2timestr(args[0].getNumber(), args[1].getNumber(), args[2].getBool())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCs2lonlatstr(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 3u) {
      throw std::runtime_error("sweCs2lonlatstr expects 3 argument(s).");
    } return stringToJsiValue(rt, swisseph::swe_cs2lonlatstr(args[0].getNumber(), args[1].getString(rt).utf8(rt), args[2].getString(rt).utf8(rt))); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}

static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_sweCs2degstr(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  try {
    if (count < 1u) {
      throw std::runtime_error("sweCs2degstr expects 1 argument(s).");
    } return stringToJsiValue(rt, swisseph::swe_cs2degstr(args[0].getNumber())); }
  catch (std::exception &e) { printStackTrace(rt, e); }
  return facebook::jsi::Value::undefined();
}


static facebook::jsi::Value __hostFunction_NativeSwissephSpecJSI_getHarmonyResfilePath(facebook::jsi::Runtime& rt, TurboModule &turboModule, const facebook::jsi::Value* args, size_t count) {
  // RN 不使用 Harmony 的 resfile 路径；保留空串以保持 TS Spec 与原生方法表一致。
  return facebook::jsi::Value(rt, facebook::jsi::String::createFromUtf8(rt, ""));
}

std::unordered_map<std::string, SwissephMethodMetadata> createMethodMap(){
  return {
    {"sweJulday", SwissephMethodMetadata {5, __hostFunction_NativeSwissephSpecJSI_sweJulday}},
    {"sweDeltat", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweDeltat}},
    {"sweRevjul", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweRevjul}},
    {"sweUtcTimeZone", SwissephMethodMetadata {7, __hostFunction_NativeSwissephSpecJSI_sweUtcTimeZone}},
    {"sweUtcToJd", SwissephMethodMetadata {7, __hostFunction_NativeSwissephSpecJSI_sweUtcToJd}},
    {"sweJdetToUtc", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweJdetToUtc}},
    {"sweJdut1ToUtc", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweJdut1ToUtc}},
    {"sweSetTopo", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweSetTopo}},
    {"sweGetPlanetName", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweGetPlanetName}},
    {"sweCalcUt", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweCalcUt}},
    {"sweCotrans", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweCotrans}},
    {"sweCalc", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweCalc}},
    {"sweHouses", SwissephMethodMetadata {5, __hostFunction_NativeSwissephSpecJSI_sweHouses}},
    {"sweHousesArmc", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweHousesArmc}},
    {"sweHousePos", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweHousePos}},
    {"sweSetSidMode", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweSetSidMode}},
    {"sweGetAyanamsaUt", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaUt}},
    {"sweSidtime", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSidtime}},
    {"sweGetAyanamsa", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsa}},
    {"sweFixstar", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweFixstar}},
    {"sweFixstarUt", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweFixstarUt}},
    {"sweHeliacalPhenoUt", SwissephMethodMetadata {7, __hostFunction_NativeSwissephSpecJSI_sweHeliacalPhenoUt}},
    {"sweHeliacalUt", SwissephMethodMetadata {7, __hostFunction_NativeSwissephSpecJSI_sweHeliacalUt}},
    {"sweVisLimitMag", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweVisLimitMag}},
    {"sweNodApsUt", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweNodApsUt}},
    {"sweHousesEx", SwissephMethodMetadata {5, __hostFunction_NativeSwissephSpecJSI_sweHousesEx}},
    {"sweHousesEx2", SwissephMethodMetadata {5, __hostFunction_NativeSwissephSpecJSI_sweHousesEx2}},
    {"sweHousesArmcEx2", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweHousesArmcEx2}},
    {"sweGetAyanamsaEx", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaEx}},
    {"sweGetAyanamsaExUt", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaExUt}},
    {"sweGetAyanamsaName", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweGetAyanamsaName}},
    {"sweFixstar2", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweFixstar2}},
    {"sweFixstar2Ut", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweFixstar2Ut}},
    {"sweFixstar2Mag", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweFixstar2Mag}},
    {"swePheno", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_swePheno}},
    {"swePhenoUt", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_swePhenoUt}},
    {"sweAzalt", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweAzalt}},
    {"sweAzaltRev", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweAzaltRev}},
    {"sweRiseTrans", SwissephMethodMetadata {8, __hostFunction_NativeSwissephSpecJSI_sweRiseTrans}},
    {"sweRiseTransTrueHor", SwissephMethodMetadata {9, __hostFunction_NativeSwissephSpecJSI_sweRiseTransTrueHor}},
    {"sweHouseName", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweHouseName}},
    {"sweDateConversion", SwissephMethodMetadata {5, __hostFunction_NativeSwissephSpecJSI_sweDateConversion}},
    {"sweTimeEqu", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweTimeEqu}},
    {"sweVersion", SwissephMethodMetadata {0, __hostFunction_NativeSwissephSpecJSI_sweVersion}},
    {"sweGetLibraryPath", SwissephMethodMetadata {0, __hostFunction_NativeSwissephSpecJSI_sweGetLibraryPath}},
    {"sweClose", SwissephMethodMetadata {0, __hostFunction_NativeSwissephSpecJSI_sweClose}},
    {"sweSetEphePath", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetEphePath}},
    {"sweSetJplFile", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetJplFile}},
    {"sweSetInterpolateNut", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetInterpolateNut}},
    {"sweSetTidAcc", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetTidAcc}},
    {"sweGetTidAcc", SwissephMethodMetadata {0, __hostFunction_NativeSwissephSpecJSI_sweGetTidAcc}},
    {"sweSetDeltaTUserdef", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetDeltaTUserdef}},
    {"sweSetLapseRate", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweSetLapseRate}},
    {"sweSetAstroModels", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweSetAstroModels}},
    {"sweGetAstroModels", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweGetAstroModels}},
    {"sweFixstarMag", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweFixstarMag}},
    {"sweNodAps", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweNodAps}},
    {"sweGauquelinSector", SwissephMethodMetadata {8, __hostFunction_NativeSwissephSpecJSI_sweGauquelinSector}},
    {"sweSolEclipseWhere", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhere}},
    {"sweLunOccultWhere", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhere}},
    {"sweSolEclipseHow", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweSolEclipseHow}},
    {"sweSolEclipseWhenLoc", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhenLoc}},
    {"sweLunOccultWhenLoc", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhenLoc}},
    {"sweSolEclipseWhenGlob", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweSolEclipseWhenGlob}},
    {"sweLunOccultWhenGlob", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweLunOccultWhenGlob}},
    {"sweLunEclipseHow", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweLunEclipseHow}},
    {"sweLunEclipseWhen", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweLunEclipseWhen}},
    {"sweLunEclipseWhenLoc", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweLunEclipseWhenLoc}},
    {"sweGetOrbitalElements", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweGetOrbitalElements}},
    {"sweOrbitMaxMinTrueDistance", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweOrbitMaxMinTrueDistance}},
    {"sweHeliacalAngle", SwissephMethodMetadata {10, __hostFunction_NativeSwissephSpecJSI_sweHeliacalAngle}},
    {"sweTopoArcusVisionis", SwissephMethodMetadata {11, __hostFunction_NativeSwissephSpecJSI_sweTopoArcusVisionis}},
    {"sweDeltatEx", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDeltatEx}},
    {"sweLmtToLat", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweLmtToLat}},
    {"sweLatToLmt", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweLatToLmt}},
    {"sweSidtime0", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweSidtime0}},
    {"sweCotransSp", SwissephMethodMetadata {7, __hostFunction_NativeSwissephSpecJSI_sweCotransSp}},
    {"sweRefrac", SwissephMethodMetadata {4, __hostFunction_NativeSwissephSpecJSI_sweRefrac}},
    {"sweRefracExtended", SwissephMethodMetadata {6, __hostFunction_NativeSwissephSpecJSI_sweRefracExtended}},
    {"sweDegnorm", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweDegnorm}},
    {"sweRadnorm", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweRadnorm}},
    {"sweRadMidp", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweRadMidp}},
    {"sweDegMidp", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDegMidp}},
    {"sweSplitDeg", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweSplitDeg}},
    {"sweCsnorm", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweCsnorm}},
    {"sweDifcsn", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDifcsn}},
    {"sweDifdegn", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDifdegn}},
    {"sweDifcs2n", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDifcs2n}},
    {"sweDifdeg2n", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDifdeg2n}},
    {"sweDifrad2n", SwissephMethodMetadata {2, __hostFunction_NativeSwissephSpecJSI_sweDifrad2n}},
    {"sweCsroundsec", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweCsroundsec}},
    {"sweD2l", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweD2l}},
    {"sweDayOfWeek", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweDayOfWeek}},
    {"sweCs2timestr", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweCs2timestr}},
    {"sweCs2lonlatstr", SwissephMethodMetadata {3, __hostFunction_NativeSwissephSpecJSI_sweCs2lonlatstr}},
    {"sweCs2degstr", SwissephMethodMetadata {1, __hostFunction_NativeSwissephSpecJSI_sweCs2degstr}},
    {"getHarmonyResfilePath", SwissephMethodMetadata {0, __hostFunction_NativeSwissephSpecJSI_getHarmonyResfilePath}}
  };
}
}
}
