#include "RNSwisseph.h"

namespace swisseph {
double swe_julday(int year, int month, int day, double hour, int gregflag) {
  return ::swe_julday(year, month, day, hour, gregflag);
}

// swe_deltat 实现
double swe_deltat(double tjd) {
  return ::swe_deltat(tjd);
}

// swe_revjul 实现
std::tuple<int, int, int, double> swe_revjul(double julday, int gregflag) {
  int year, month, day;
  double hour;
  ::swe_revjul(julday, gregflag, &year, &month, &day, &hour);
  return std::make_tuple(year, month, day, hour);
}

// swe_utc_time_zone 实现
std::tuple<int, int, int, int, int, double> swe_utc_time_zone(
  int iyear, int imonth, int iday, int ihour, int imin, double isec, double timezone) {
  int oyear, omonth, oday, ohour, omin;
  double osec;
  ::swe_utc_time_zone(iyear, imonth, iday, ihour, imin, isec, timezone, &oyear, &omonth, &oday, &ohour, &omin, &osec);
  return std::make_tuple(oyear, omonth, oday, ohour, omin, osec);
}

std::map<std::string, double> swe_utc_to_jd(int year, int month, int day, int hour, int min, double sec, int gregflag) {
  double dret[2] = {0};
  char serr[AS_MAXCH] = {0};
  int result = ::swe_utc_to_jd(year, month, day, hour, min, sec, gregflag, dret, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"tjd_et", dret[0]}, {"tjd_ut", dret[1]}};
}

std::tuple<int, int, int, int, int, double> swe_jdet_to_utc(double tjd_et, int gregflag) {
  int iyear, imonth, iday, ihour, imin;
  double dsec;
  ::swe_jdet_to_utc(tjd_et, gregflag, &iyear, &imonth, &iday, &ihour, &imin, &dsec);
  return std::make_tuple(iyear, imonth, iday, ihour, imin, dsec);
}

std::tuple<int, int, int, int, int, double> swe_jdut1_to_utc(double tjd_ut, int gregflag) {
  int iyear, imonth, iday, ihour, imin;
  double dsec;
  ::swe_jdut1_to_utc(tjd_ut, gregflag, &iyear, &imonth, &iday, &ihour, &imin, &dsec);
  return std::make_tuple(iyear, imonth, iday, ihour, imin, dsec);
}

void swe_set_topo(double geolon, double geolat, double altitude) {
  ::swe_set_topo(geolon, geolat, altitude);
}

std::string swe_get_planet_name(int ipl) {
  char name[AS_MAXCH];
  ::swe_get_planet_name(ipl, name);
  return std::string(name);
}

std::map<std::string, double> swe_calc_ut(double tjd_ut, int ipl, int iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  int result = ::swe_calc_ut(tjd_ut, ipl, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}, {"longitudeSpeed", xx[3]}, {"latitudeSpeed", xx[4]}, {"distanceSpeed", xx[5]}};
}

std::map<std::string, double> swe_cotrans(double longitude, double latitude, double distance, double eps) {
  double xin[3] = {longitude, latitude, distance};
  double xout[3] = {0};
  ::swe_cotrans(xin, xout, eps);
  return {{"longitude", xout[0]}, {"latitude", xout[1]}, {"distance", xout[2]}};
}

std::map<std::string, double> swe_calc(double tjd, int ipl, int iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  int result = ::swe_calc(tjd, ipl, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}, {"longitudeSpeed", xx[3]}, {"latitudeSpeed", xx[4]}, {"distanceSpeed", xx[5]}};
}

std::map<std::string, std::vector<double>> swe_houses(double tjd_ut, int iflag, double geolat, double geolon,const std::string &hsys) {
  double cusps[13] = {0}, ascmc[10] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  int result = ::swe_houses_ex(tjd_ut, iflag, geolat, geolon, hsys_char, cusps, ascmc);
  if (result < 0) {
    throw std::runtime_error("Can't calculate houses.");
  }
  return {{"cusp", std::vector<double>(cusps, cusps + 13)}, {"ascmc", std::vector<double>(ascmc, ascmc + 10)}};
}

std::map<std::string, std::vector<double>> swe_houses_armc(double armc, double geolat, double eps,const std::string &hsys) {
  double cusps[13] = {0}, ascmc[10] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  int result = ::swe_houses_armc(armc, geolat, eps, hsys_char, cusps, ascmc);
  if (result < 0) {
    throw std::runtime_error("Can't calculate houses.");
  }
  return {{"cusp", std::vector<double>(cusps, cusps + 13)}, {"ascmc", std::vector<double>(ascmc, ascmc + 10)}};
}

std::map<std::string, std::vector<double>> swe_nod_aps_ut(double tjd_ut, int ipl, int iflag,int method) {
  double xnasc[6] = {0}, xndsc[6] = {0}, xperi[6] = {0}, xaphe[6] = {0};
  char serr[AS_MAXCH] = {0};
  int result = ::swe_nod_aps_ut(tjd_ut, ipl, iflag, method, xnasc, xndsc, xperi,xaphe, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"ascending", std::vector<double>(xnasc, xnasc + 6)}, {"descending", std::vector<double>(xndsc, xndsc + 6)},{"perihelion", std::vector<double>(xperi, xperi + 6)},{"aphelion", std::vector<double>(xaphe, xaphe + 6)}};
}


void swe_set_sid_mode(int sid_mode, double t0, double ayan_t0) {
  ::swe_set_sid_mode(sid_mode, t0, ayan_t0);
}

double swe_get_ayanamsa_ut(double tjd_ut) {
  return ::swe_get_ayanamsa_ut(tjd_ut);
}

double swe_sidtime(double tjd_ut) {
  return ::swe_sidtime(tjd_ut);
}

double swe_get_ayanamsa(double tjd_et) {
  return ::swe_get_ayanamsa(tjd_et);
}

std::map<std::string, double> swe_fixstar(const std::string &star, double tjd, int iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  // SE writes the resolved star name back into the input buffer.
  char star_name[AS_MAXCH];
  std::strncpy(star_name, star.c_str(), AS_MAXCH - 1);
  star_name[AS_MAXCH - 1] = '\0';
  int32 result = ::swe_fixstar(star_name, tjd, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}};
}

std::map<std::string, double> swe_fixstar_ut(const std::string &star, double tjd_ut, int iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  // SE writes the resolved star name back into the input buffer.
  char star_name[AS_MAXCH];
  std::strncpy(star_name, star.c_str(), AS_MAXCH - 1);
  star_name[AS_MAXCH - 1] = '\0';
  int32 result = ::swe_fixstar_ut(star_name, tjd_ut, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}};
}


static std::string error_string(const char *serr);

HeliacalPhenoResult swe_heliacal_pheno_ut(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int event_type, int helflag) {
  if (dgeo.size() < 3 || datm.size() < 3 || dobs.size() < 6) {
    throw std::runtime_error("swe_heliacal_pheno_ut expects dgeo[3], datm[3], dobs[6].");
  }
  // SE documents a 50-double output buffer and fills the first 31 values.
  double darr[50] = {0};
  char serr[AS_MAXCH] = {0};
  char name[AS_MAXCH];
  std::strncpy(name, object_name.c_str(), AS_MAXCH - 1);
  name[AS_MAXCH - 1] = '\0';

  int32 retflag = ::swe_heliacal_pheno_ut(tjd_ut, dgeo.data(), datm.data(), dobs.data(), name, event_type, helflag, darr, serr);
  if (retflag < 0) {
    return {retflag, error_string(serr), {}};
  }
  return {retflag, std::string(), std::vector<double>(darr, darr + 31)};
}

HeliacalEventResult swe_heliacal_ut(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int event_type, int helflag) {
  if (dgeo.size() < 3 || datm.size() < 3 || dobs.size() < 6) {
    throw std::runtime_error("swe_heliacal_ut expects dgeo[3], datm[3], dobs[6].");
  }
  double dret[50] = {0};
  char serr[AS_MAXCH] = {0};
  char name[AS_MAXCH];
  std::strncpy(name, object_name.c_str(), AS_MAXCH - 1);
  name[AS_MAXCH - 1] = '\0';
  int32 retflag = ::swe_heliacal_ut(tjd_ut, dgeo.data(), datm.data(), dobs.data(), name, event_type, helflag, dret, serr);
  if (retflag < 0) {
    return {retflag, error_string(serr), {}};
  }
  return {retflag, std::string(), std::vector<double>(dret, dret + 3)};
}
VisLimitMagResult swe_vis_limit_mag(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int helflag) {
  if (dgeo.size() < 3 || datm.size() < 3 || dobs.size() < 6) {
    throw std::runtime_error("swe_vis_limit_mag expects dgeo[3], datm[3], dobs[6].");
  }
  double dret[50] = {0};
  char serr[AS_MAXCH] = {0};
  char name[AS_MAXCH];
  std::strncpy(name, object_name.c_str(), AS_MAXCH - 1);
  name[AS_MAXCH - 1] = '\0';
  int32 retflag = ::swe_vis_limit_mag(tjd_ut, dgeo.data(), datm.data(), dobs.data(), name, helflag, dret, serr);
  if (retflag < 0) {
    return {retflag, error_string(serr), {}};
  }
  return {retflag, std::string(), std::vector<double>(dret, dret + 7)};
}

static void copy_star_name(const std::string &star, char *out) {
  std::strncpy(out, star.c_str(), AS_MAXCH - 1);
  out[AS_MAXCH - 1] = '\0';
}

std::map<std::string, std::vector<double>> swe_houses_ex(double tjd_ut, int32 iflag, double geolat, double geolon, const std::string &hsys) {
  double cusps[13] = {0};
  double ascmc[10] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  int32 result = ::swe_houses_ex(tjd_ut, iflag, geolat, geolon, hsys_char, cusps, ascmc);
  if (result < 0) {
    throw std::runtime_error("Can't calculate houses.");
  }
  return {{"cusp", std::vector<double>(cusps, cusps + 13)}, {"ascmc", std::vector<double>(ascmc, ascmc + 10)}};
}

std::map<std::string, std::vector<double>> swe_houses_ex2(double tjd_ut, int32 iflag, double geolat, double geolon, const std::string &hsys) {
  double cusps[13] = {0};
  double ascmc[10] = {0};
  double cusp_speed[13] = {0};
  double ascmc_speed[10] = {0};
  char serr[AS_MAXCH] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  int32 result = ::swe_houses_ex2(tjd_ut, iflag, geolat, geolon, hsys_char, cusps, ascmc, cusp_speed, ascmc_speed, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"cusp", std::vector<double>(cusps, cusps + 13)},
          {"ascmc", std::vector<double>(ascmc, ascmc + 10)},
          {"cuspSpeed", std::vector<double>(cusp_speed, cusp_speed + 13)},
          {"ascmcSpeed", std::vector<double>(ascmc_speed, ascmc_speed + 10)}};
}

std::map<std::string, std::vector<double>> swe_houses_armc_ex2(double armc, double geolat, double eps, const std::string &hsys) {
  double cusps[13] = {0};
  double ascmc[10] = {0};
  double cusp_speed[13] = {0};
  double ascmc_speed[10] = {0};
  char serr[AS_MAXCH] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  int32 result = ::swe_houses_armc_ex2(armc, geolat, eps, hsys_char, cusps, ascmc, cusp_speed, ascmc_speed, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"cusp", std::vector<double>(cusps, cusps + 13)},
          {"ascmc", std::vector<double>(ascmc, ascmc + 10)},
          {"cuspSpeed", std::vector<double>(cusp_speed, cusp_speed + 13)},
          {"ascmcSpeed", std::vector<double>(ascmc_speed, ascmc_speed + 10)}};
}

double swe_get_ayanamsa_ex(double tjd_et, int32 iflag) {
  double daya = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_get_ayanamsa_ex(tjd_et, iflag, &daya, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return daya;
}

double swe_get_ayanamsa_ex_ut(double tjd_ut, int32 iflag) {
  double daya = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_get_ayanamsa_ex_ut(tjd_ut, iflag, &daya, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return daya;
}

std::string swe_get_ayanamsa_name(int32 sid_mode) {
  const char *name = ::swe_get_ayanamsa_name(sid_mode);
  return name == nullptr ? std::string() : std::string(name);
}

std::map<std::string, double> swe_fixstar2(const std::string &star, double tjd, int32 iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(star, star_name);
  int32 result = ::swe_fixstar2(star_name, tjd, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}};
}

std::map<std::string, double> swe_fixstar2_ut(const std::string &star, double tjd_ut, int32 iflag) {
  double xx[6] = {0};
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(star, star_name);
  int32 result = ::swe_fixstar2_ut(star_name, tjd_ut, iflag, xx, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"longitude", xx[0]}, {"latitude", xx[1]}, {"distance", xx[2]}};
}

double swe_fixstar2_mag(const std::string &star) {
  double mag = 0;
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(star, star_name);
  int32 result = ::swe_fixstar2_mag(star_name, &mag, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return mag;
}

std::vector<double> swe_pheno(double tjd, int32 ipl, int32 iflag) {
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_pheno(tjd, ipl, iflag, attr, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return std::vector<double>(attr, attr + 20);
}

std::vector<double> swe_pheno_ut(double tjd_ut, int32 ipl, int32 iflag) {
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_pheno_ut(tjd_ut, ipl, iflag, attr, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return std::vector<double>(attr, attr + 20);
}

std::vector<double> swe_azalt(double tjd_ut, int32 calc_flag, const std::vector<double> &geopos, double atpress, double attemp, const std::vector<double> &xin) {
  if (geopos.size() < 3 || xin.size() < 3) {
    throw std::runtime_error("swe_azalt expects geopos[3] and xin[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double in[3] = {xin[0], xin[1], xin[2]};
  double xaz[3] = {0};
  ::swe_azalt(tjd_ut, calc_flag, gp, atpress, attemp, in, xaz);
  return std::vector<double>(xaz, xaz + 3);
}

std::vector<double> swe_azalt_rev(double tjd_ut, int32 calc_flag, const std::vector<double> &geopos, const std::vector<double> &xin) {
  if (geopos.size() < 3 || xin.size() < 3) {
    throw std::runtime_error("swe_azalt_rev expects geopos[3] and xin[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double in[3] = {xin[0], xin[1], xin[2]};
  double xout[3] = {0};
  ::swe_azalt_rev(tjd_ut, calc_flag, gp, in, xout);
  return std::vector<double>(xout, xout + 3);
}

std::map<std::string, double> swe_rise_trans(double tjd_ut, int32 ipl, const std::string &starname, int32 epheflag, int32 rsmi, const std::vector<double> &geopos, double atpress, double attemp) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_rise_trans expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double tret = 0;
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 result = ::swe_rise_trans(tjd_ut, ipl, star_ptr, epheflag, rsmi, gp, atpress, attemp, &tret, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"tret", tret}, {"retflag", static_cast<double>(result)}};
}

std::map<std::string, double> swe_rise_trans_true_hor(double tjd_ut, int32 ipl, const std::string &starname, int32 epheflag, int32 rsmi, const std::vector<double> &geopos, double atpress, double attemp, double horhgt) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_rise_trans_true_hor expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double tret = 0;
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 result = ::swe_rise_trans_true_hor(tjd_ut, ipl, star_ptr, epheflag, rsmi, gp, atpress, attemp, horhgt, &tret, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return {{"tret", tret}, {"retflag", static_cast<double>(result)}};
}

std::string swe_house_name(int32 hsys) {
  const char *name = ::swe_house_name(hsys);
  return name == nullptr ? std::string() : std::string(name);
}

double swe_date_conversion(int year, int month, int day, double utime, const std::string &cal) {
  double tjd = 0;
  char cal_char = cal.empty() ? 'g' : cal[0];
  int result = ::swe_date_conversion(year, month, day, utime, cal_char, &tjd);
  if (result < 0) {
    throw std::runtime_error("Invalid date for swe_date_conversion.");
  }
  return tjd;
}

double swe_time_equ(double tjd_ut) {
  double e = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_time_equ(tjd_ut, &e, serr);
  if (result < 0) {
    throw std::runtime_error(serr);
  }
  return e;
}

std::string swe_version() {
  char version[AS_MAXCH] = {0};
  ::swe_version(version);
  return std::string(version);
}

std::string swe_get_library_path() {
  char path[AS_MAXCH] = {0};
  ::swe_get_library_path(path);
  return std::string(path);
}

void swe_set_ephe_path(const char* path) {
  ::swe_set_ephe_path(const_cast<char*>(path));
}

void swe_close() {
  ::swe_close();
}

static std::string error_string(const char *serr) {
  return (serr != nullptr && serr[0] != '\0') ? std::string(serr) : std::string();
}

double swe_house_pos(double armc, double geolat, double eps, const std::string &hsys, double longitude, double latitude) {
  double xpin[2] = {longitude, latitude};
  char serr[AS_MAXCH] = {0};
  char hsys_char = hsys.empty() ? 'P' : hsys[0];
  double result = ::swe_house_pos(armc, geolat, eps, hsys_char, xpin, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr).empty() ? "Can't calculate house position." : error_string(serr));
  }
  return result;
}

double swe_fixstar_mag(const std::string &star) {
  double mag = 0;
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(star, star_name);
  int32 result = ::swe_fixstar_mag(star_name, &mag, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return mag;
}

std::map<std::string, std::vector<double>> swe_nod_aps(double tjd_et, int32 ipl, int32 iflag, int32 method) {
  double xnasc[6] = {0}, xndsc[6] = {0}, xperi[6] = {0}, xaphe[6] = {0};
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_nod_aps(tjd_et, ipl, iflag, method, xnasc, xndsc, xperi, xaphe, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return {{"ascending", std::vector<double>(xnasc, xnasc + 6)},
          {"descending", std::vector<double>(xndsc, xndsc + 6)},
          {"perihelion", std::vector<double>(xperi, xperi + 6)},
          {"aphelion", std::vector<double>(xaphe, xaphe + 6)}};
}

double swe_gauquelin_sector(double t_ut, int32 ipl, const std::string &starname, int32 iflag, int32 imeth, const std::vector<double> &geopos, double atpress, double attemp) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_gauquelin_sector expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double dgsect = 0;
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 result = ::swe_gauquelin_sector(t_ut, ipl, star_ptr, iflag, imeth, gp, atpress, attemp, &dgsect, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return dgsect;
}

EclipseWhereResult swe_sol_eclipse_where(double tjd_ut, int32 ifl) {
  double geopos[10] = {0};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_sol_eclipse_where(tjd_ut, ifl, geopos, attr, serr);
  return {retflag, error_string(serr), std::vector<double>(geopos, geopos + 10), std::vector<double>(attr, attr + 20)};
}

EclipseWhereResult swe_lun_occult_where(double tjd_ut, int32 ipl, const std::string &starname, int32 ifl) {
  double geopos[10] = {0};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 retflag = ::swe_lun_occult_where(tjd_ut, ipl, star_ptr, ifl, geopos, attr, serr);
  return {retflag, error_string(serr), std::vector<double>(geopos, geopos + 10), std::vector<double>(attr, attr + 20)};
}

EclipseHowResult swe_sol_eclipse_how(double tjd_ut, int32 ifl, const std::vector<double> &geopos) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_sol_eclipse_how expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_sol_eclipse_how(tjd_ut, ifl, gp, attr, serr);
  return {retflag, error_string(serr), std::vector<double>(attr, attr + 20)};
}

EclipseWhenLocResult swe_sol_eclipse_when_loc(double tjd_start, int32 ifl, const std::vector<double> &geopos, int32 backward) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_sol_eclipse_when_loc expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double tret[10] = {0};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_sol_eclipse_when_loc(tjd_start, ifl, gp, tret, attr, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10), std::vector<double>(attr, attr + 20)};
}

EclipseWhenLocResult swe_lun_occult_when_loc(double tjd_start, int32 ipl, const std::string &starname, int32 ifl, const std::vector<double> &geopos, int32 backward) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_lun_occult_when_loc expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double tret[10] = {0};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 retflag = ::swe_lun_occult_when_loc(tjd_start, ipl, star_ptr, ifl, gp, tret, attr, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10), std::vector<double>(attr, attr + 20)};
}

EclipseWhenResult swe_sol_eclipse_when_glob(double tjd_start, int32 ifl, int32 ifltype, int32 backward) {
  double tret[10] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_sol_eclipse_when_glob(tjd_start, ifl, ifltype, tret, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10)};
}

EclipseWhenResult swe_lun_occult_when_glob(double tjd_start, int32 ipl, const std::string &starname, int32 ifl, int32 ifltype, int32 backward) {
  double tret[10] = {0};
  char serr[AS_MAXCH] = {0};
  char star_name[AS_MAXCH];
  copy_star_name(starname, star_name);
  char *star_ptr = starname.empty() ? nullptr : star_name;
  int32 retflag = ::swe_lun_occult_when_glob(tjd_start, ipl, star_ptr, ifl, ifltype, tret, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10)};
}

EclipseHowResult swe_lun_eclipse_how(double tjd_ut, int32 ifl, const std::vector<double> &geopos) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_lun_eclipse_how expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_lun_eclipse_how(tjd_ut, ifl, gp, attr, serr);
  return {retflag, error_string(serr), std::vector<double>(attr, attr + 20)};
}

EclipseWhenResult swe_lun_eclipse_when(double tjd_start, int32 ifl, int32 ifltype, int32 backward) {
  double tret[10] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_lun_eclipse_when(tjd_start, ifl, ifltype, tret, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10)};
}

EclipseWhenLocResult swe_lun_eclipse_when_loc(double tjd_start, int32 ifl, const std::vector<double> &geopos, int32 backward) {
  if (geopos.size() < 3) {
    throw std::runtime_error("swe_lun_eclipse_when_loc expects geopos[3].");
  }
  double gp[3] = {geopos[0], geopos[1], geopos[2]};
  double tret[10] = {0};
  double attr[20] = {0};
  char serr[AS_MAXCH] = {0};
  int32 retflag = ::swe_lun_eclipse_when_loc(tjd_start, ifl, gp, tret, attr, backward, serr);
  return {retflag, error_string(serr), std::vector<double>(tret, tret + 10), std::vector<double>(attr, attr + 20)};
}

std::map<std::string, double> swe_get_orbital_elements(double tjd_et, int32 ipl, int32 iflag) {
  double dret[50] = {0};
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_get_orbital_elements(tjd_et, ipl, iflag, dret, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return {{"semimajorAxis", dret[0]},
          {"eccentricity", dret[1]},
          {"inclination", dret[2]},
          {"ascendingNode", dret[3]},
          {"argumentOfPeriapsis", dret[4]},
          {"longitudeOfPeriapsis", dret[5]},
          {"meanAnomaly", dret[6]},
          {"trueAnomaly", dret[7]},
          {"eccentricAnomaly", dret[8]},
          {"meanLongitude", dret[9]},
          {"siderealPeriod", dret[10]},
          {"dailyMotion", dret[11]},
          {"tropicalPeriod", dret[12]},
          {"synodicPeriod", dret[13]},
          {"perihelionTime", dret[14]},
          {"perihelionDistance", dret[15]},
          {"aphelionDistance", dret[16]}};
}

std::map<std::string, double> swe_orbit_max_min_true_distance(double tjd_et, int32 ipl, int32 iflag) {
  double dmax = 0, dmin = 0, dtrue = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_orbit_max_min_true_distance(tjd_et, ipl, iflag, &dmax, &dmin, &dtrue, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return {{"maxDistance", dmax}, {"minDistance", dmin}, {"trueDistance", dtrue}};
}

std::vector<double> swe_heliacal_angle(double tjd_ut, const std::vector<double> &dgeo, const std::vector<double> &datm, const std::vector<double> &dobs, int32 helflag, double mag, double azi_obj, double azi_sun, double azi_moon, double alt_moon) {
  if (dgeo.size() < 3 || datm.size() < 3 || dobs.size() < 6) {
    throw std::runtime_error("swe_heliacal_angle expects dgeo[3], datm[3], dobs[6].");
  }
  double geo[3] = {dgeo[0], dgeo[1], dgeo[2]};
  double atm[3] = {datm[0], datm[1], datm[2]};
  double obs[6] = {dobs[0], dobs[1], dobs[2], dobs[3], dobs[4], dobs[5]};
  double dret[50] = {0};
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_heliacal_angle(tjd_ut, geo, atm, obs, helflag, mag, azi_obj, azi_sun, azi_moon, alt_moon, dret, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return std::vector<double>(dret, dret + 3);
}

double swe_topo_arcus_visionis(double tjd_ut, const std::vector<double> &dgeo, const std::vector<double> &datm, const std::vector<double> &dobs, int32 helflag, double mag, double azi_obj, double alt_obj, double azi_sun, double azi_moon, double alt_moon) {
  if (dgeo.size() < 3 || datm.size() < 3 || dobs.size() < 6) {
    throw std::runtime_error("swe_topo_arcus_visionis expects dgeo[3], datm[3], dobs[6].");
  }
  double geo[3] = {dgeo[0], dgeo[1], dgeo[2]};
  double atm[3] = {datm[0], datm[1], datm[2]};
  double obs[6] = {dobs[0], dobs[1], dobs[2], dobs[3], dobs[4], dobs[5]};
  double dret = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_topo_arcus_visionis(tjd_ut, geo, atm, obs, helflag, mag, azi_obj, alt_obj, azi_sun, azi_moon, alt_moon, &dret, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return dret;
}

void swe_set_jpl_file(const std::string &fname) {
  char name[AS_MAXCH];
  copy_star_name(fname, name);
  ::swe_set_jpl_file(name);
}

void swe_set_interpolate_nut(bool do_interpolate) {
  ::swe_set_interpolate_nut(do_interpolate ? 1 : 0);
}

double swe_get_tid_acc() {
  return ::swe_get_tid_acc();
}

void swe_set_tid_acc(double t_acc) {
  ::swe_set_tid_acc(t_acc);
}

void swe_set_delta_t_userdef(double dt) {
  ::swe_set_delta_t_userdef(dt);
}

void swe_set_lapse_rate(double lapse_rate) {
  ::swe_set_lapse_rate(lapse_rate);
}

void swe_set_astro_models(const std::string &samod, int32 iflag) {
  char models[AS_MAXCH];
  copy_star_name(samod, models);
  ::swe_set_astro_models(models, iflag);
}

std::string swe_get_astro_models(const std::string &samod, int32 iflag) {
  char models[AS_MAXCH];
  // SE writes an unbounded model description; use a heap buffer.
  std::vector<char> details(65536, 0);
  copy_star_name(samod, models);
  ::swe_get_astro_models(models, details.data(), iflag);
  return std::string(details.data());
}

double swe_deltat_ex(double tjd, int32 iflag) {
  char serr[AS_MAXCH] = {0};
  return ::swe_deltat_ex(tjd, iflag, serr);
}

double swe_lmt_to_lat(double tjd_lmt, double geolon) {
  double tjd_lat = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_lmt_to_lat(tjd_lmt, geolon, &tjd_lat, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return tjd_lat;
}

double swe_lat_to_lmt(double tjd_lat, double geolon) {
  double tjd_lmt = 0;
  char serr[AS_MAXCH] = {0};
  int32 result = ::swe_lat_to_lmt(tjd_lat, geolon, &tjd_lmt, serr);
  if (result < 0) {
    throw std::runtime_error(error_string(serr));
  }
  return tjd_lmt;
}

double swe_sidtime0(double tjd_ut, double eps, double nut) {
  return ::swe_sidtime0(tjd_ut, eps, nut);
}

std::map<std::string, double> swe_cotrans_sp(double longitude, double latitude, double distance, double longitudeSpeed, double latitudeSpeed, double distanceSpeed, double eps) {
  double xpo[6] = {longitude, latitude, distance, longitudeSpeed, latitudeSpeed, distanceSpeed};
  double xpn[6] = {0};
  ::swe_cotrans_sp(xpo, xpn, eps);
  return {{"longitude", xpn[0]},
          {"latitude", xpn[1]},
          {"distance", xpn[2]},
          {"longitudeSpeed", xpn[3]},
          {"latitudeSpeed", xpn[4]},
          {"distanceSpeed", xpn[5]}};
}

double swe_refrac(double inalt, double atpress, double attemp, int32 calc_flag) {
  return ::swe_refrac(inalt, atpress, attemp, calc_flag);
}

std::vector<double> swe_refrac_extended(double inalt, double geoalt, double atpress, double attemp, double lapse_rate, int32 calc_flag) {
  double dret[4] = {0};
  ::swe_refrac_extended(inalt, geoalt, atpress, attemp, lapse_rate, calc_flag, dret);
  return std::vector<double>(dret, dret + 4);
}

double swe_degnorm(double x) {
  return ::swe_degnorm(x);
}

double swe_radnorm(double x) {
  return ::swe_radnorm(x);
}

double swe_rad_midp(double x1, double x0) {
  return ::swe_rad_midp(x1, x0);
}

double swe_deg_midp(double x1, double x0) {
  return ::swe_deg_midp(x1, x0);
}

std::map<std::string, double> swe_split_deg(double ddeg, int32 roundflag) {
  int32 ideg = 0, imin = 0, isec = 0, isgn = 0;
  double dsecfr = 0;
  ::swe_split_deg(ddeg, roundflag, &ideg, &imin, &isec, &dsecfr, &isgn);
  return {{"sign", static_cast<double>(isgn)},
          {"degrees", static_cast<double>(ideg)},
          {"minutes", static_cast<double>(imin)},
          {"seconds", static_cast<double>(isec)},
          {"secondFraction", dsecfr}};
}

double swe_csnorm(double p) {
  return static_cast<double>(::swe_csnorm(static_cast<centisec>(p)));
}

double swe_difcsn(double p1, double p2) {
  return static_cast<double>(::swe_difcsn(static_cast<centisec>(p1), static_cast<centisec>(p2)));
}

double swe_difdegn(double p1, double p2) {
  return ::swe_difdegn(p1, p2);
}

double swe_difcs2n(double p1, double p2) {
  return static_cast<double>(::swe_difcs2n(static_cast<centisec>(p1), static_cast<centisec>(p2)));
}

double swe_difdeg2n(double p1, double p2) {
  return ::swe_difdeg2n(p1, p2);
}

double swe_difrad2n(double p1, double p2) {
  return ::swe_difrad2n(p1, p2);
}

double swe_csroundsec(double x) {
  return static_cast<double>(::swe_csroundsec(static_cast<centisec>(x)));
}

int32 swe_d2l(double x) {
  return ::swe_d2l(x);
}

int swe_day_of_week(double jd) {
  return ::swe_day_of_week(jd);
}

std::string swe_cs2timestr(double t, int sep, bool suppressZero) {
  char buf[AS_MAXCH] = {0};
  ::swe_cs2timestr(static_cast<CSEC>(t), sep, suppressZero ? 1 : 0, buf);
  return std::string(buf);
}

std::string swe_cs2lonlatstr(double t, const std::string &pchar, const std::string &mchar) {
  char buf[AS_MAXCH] = {0};
  char p = pchar.empty() ? ' ' : pchar[0];
  char m = mchar.empty() ? ' ' : mchar[0];
  ::swe_cs2lonlatstr(static_cast<CSEC>(t), p, m, buf);
  return std::string(buf);
}

std::string swe_cs2degstr(double t) {
  char buf[AS_MAXCH] = {0};
  ::swe_cs2degstr(static_cast<CSEC>(t), buf);
  return std::string(buf);
}


std::string getPath(){
  return swed.ephepath;
}
}
