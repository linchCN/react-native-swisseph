#ifndef SWISSEPH_H
#define SWISSEPH_H
extern "C" {
  #include "swephexp.h"
  #include "sweph.h"
}
#include <tuple>
#include <map>
#include <string>
#include <vector>

namespace swisseph {
  double swe_julday(int year, int month, int day, double hour, int gregflag);
  double swe_deltat(double tjd);
  std::tuple<int, int, int, double> swe_revjul(double julday, int gregflag);
  std::tuple<int, int, int, int, int, double> swe_utc_time_zone(int iyear, int imonth, int iday, int ihour, int imin, double isec, double timezone);
  std::map<std::string, double> swe_utc_to_jd(int year, int month, int day, int hour, int min, double sec, int gregflag);
  std::tuple<int, int, int, int, int, double> swe_jdet_to_utc(double tjd_et, int gregflag);
  std::tuple<int, int, int, int, int, double> swe_jdut1_to_utc(double tjd_ut, int gregflag);
  void swe_set_topo(double geolon, double geolat, double altitude);
  std::string swe_get_planet_name(int ipl);
  std::map<std::string, double> swe_calc_ut(double tjd_ut, int ipl, int iflag);
  std::map<std::string, double> swe_cotrans(double longitude, double latitude, double distance, double eps);
  std::map<std::string, double> swe_calc(double tjd, int ipl, int iflag);
  std::map<std::string, std::vector<double>> swe_houses(double tjd_ut, int iflag, double geolat, double geolon, const std::string &hsys);
  std::map<std::string, std::vector<double>> swe_houses_armc(double armc, double geolat, double eps, const std::string &hsys);
  double swe_house_pos(double armc, double geolat, double eps, const std::string &hsys, double longitude, double latitude);
  std::map<std::string, std::vector<double>> swe_nod_aps_ut(double tjd_ut, int ipl, int iflag,int method);
  void swe_set_sid_mode(int sid_mode, double t0, double ayan_t0);
  double swe_get_ayanamsa_ut(double tjd_ut);
  double swe_sidtime(double tjd_ut);
  double swe_get_ayanamsa(double tjd_et);
  std::map<std::string, double> swe_fixstar(const std::string &star, double tjd, int iflag);
  std::map<std::string, double> swe_fixstar_ut(const std::string &star, double tjd_ut, int iflag);
  struct HeliacalPhenoResult {
    int32 retflag;
    std::string error;
    std::vector<double> values;
  };
  struct HeliacalEventResult {
    int32 retflag;
    std::string error;
    std::vector<double> tret;
  };
  struct VisLimitMagResult {
    int32 retflag;
    std::string error;
    std::vector<double> values;
  };

  HeliacalPhenoResult swe_heliacal_pheno_ut(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int event_type, int helflag);
  HeliacalEventResult swe_heliacal_ut(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int event_type, int helflag);
  VisLimitMagResult swe_vis_limit_mag(double tjd_ut, std::vector<double> dgeo, std::vector<double> datm, std::vector<double> dobs, const std::string& object_name, int helflag);
  std::map<std::string, std::vector<double>> swe_houses_ex(double tjd_ut, int32 iflag, double geolat, double geolon, const std::string &hsys);
  std::map<std::string, std::vector<double>> swe_houses_ex2(double tjd_ut, int32 iflag, double geolat, double geolon, const std::string &hsys);
  std::map<std::string, std::vector<double>> swe_houses_armc_ex2(double armc, double geolat, double eps, const std::string &hsys);
  double swe_get_ayanamsa_ex(double tjd_et, int32 iflag);
  double swe_get_ayanamsa_ex_ut(double tjd_ut, int32 iflag);
  std::string swe_get_ayanamsa_name(int32 sid_mode);
  std::map<std::string, double> swe_fixstar2(const std::string &star, double tjd, int32 iflag);
  std::map<std::string, double> swe_fixstar2_ut(const std::string &star, double tjd_ut, int32 iflag);
  double swe_fixstar2_mag(const std::string &star);
  std::vector<double> swe_pheno(double tjd, int32 ipl, int32 iflag);
  std::vector<double> swe_pheno_ut(double tjd_ut, int32 ipl, int32 iflag);
  std::vector<double> swe_azalt(double tjd_ut, int32 calc_flag, const std::vector<double> &geopos, double atpress, double attemp, const std::vector<double> &xin);
  std::vector<double> swe_azalt_rev(double tjd_ut, int32 calc_flag, const std::vector<double> &geopos, const std::vector<double> &xin);
  std::map<std::string, double> swe_rise_trans(double tjd_ut, int32 ipl, const std::string &starname, int32 epheflag, int32 rsmi, const std::vector<double> &geopos, double atpress, double attemp);
  std::map<std::string, double> swe_rise_trans_true_hor(double tjd_ut, int32 ipl, const std::string &starname, int32 epheflag, int32 rsmi, const std::vector<double> &geopos, double atpress, double attemp, double horhgt);
  std::string swe_house_name(int32 hsys);
  double swe_date_conversion(int year, int month, int day, double utime, const std::string &cal);
  double swe_time_equ(double tjd_ut);
  std::string swe_version();
  std::string swe_get_library_path();
  void swe_set_ephe_path(const char* path);
  void swe_close();

  // 0.3.0 剩余公开 API
  double swe_fixstar_mag(const std::string &star);
  std::map<std::string, std::vector<double>> swe_nod_aps(double tjd_et, int32 ipl, int32 iflag, int32 method);
  double swe_gauquelin_sector(double t_ut, int32 ipl, const std::string &starname, int32 iflag, int32 imeth, const std::vector<double> &geopos, double atpress, double attemp);

  struct EclipseWhereResult {
    int32 retflag;
    std::string error;
    std::vector<double> geopos;
    std::vector<double> attr;
  };
  struct EclipseHowResult {
    int32 retflag;
    std::string error;
    std::vector<double> attr;
  };
  struct EclipseWhenResult {
    int32 retflag;
    std::string error;
    std::vector<double> tret;
  };
  struct EclipseWhenLocResult {
    int32 retflag;
    std::string error;
    std::vector<double> tret;
    std::vector<double> attr;
  };

  EclipseWhereResult swe_sol_eclipse_where(double tjd_ut, int32 ifl);
  EclipseWhereResult swe_lun_occult_where(double tjd_ut, int32 ipl, const std::string &starname, int32 ifl);
  EclipseHowResult swe_sol_eclipse_how(double tjd_ut, int32 ifl, const std::vector<double> &geopos);
  EclipseWhenLocResult swe_sol_eclipse_when_loc(double tjd_start, int32 ifl, const std::vector<double> &geopos, int32 backward);
  EclipseWhenLocResult swe_lun_occult_when_loc(double tjd_start, int32 ipl, const std::string &starname, int32 ifl, const std::vector<double> &geopos, int32 backward);
  EclipseWhenResult swe_sol_eclipse_when_glob(double tjd_start, int32 ifl, int32 ifltype, int32 backward);
  EclipseWhenResult swe_lun_occult_when_glob(double tjd_start, int32 ipl, const std::string &starname, int32 ifl, int32 ifltype, int32 backward);
  EclipseHowResult swe_lun_eclipse_how(double tjd_ut, int32 ifl, const std::vector<double> &geopos);
  EclipseWhenResult swe_lun_eclipse_when(double tjd_start, int32 ifl, int32 ifltype, int32 backward);
  EclipseWhenLocResult swe_lun_eclipse_when_loc(double tjd_start, int32 ifl, const std::vector<double> &geopos, int32 backward);

  std::map<std::string, double> swe_get_orbital_elements(double tjd_et, int32 ipl, int32 iflag);
  std::map<std::string, double> swe_orbit_max_min_true_distance(double tjd_et, int32 ipl, int32 iflag);
  std::vector<double> swe_heliacal_angle(double tjd_ut, const std::vector<double> &dgeo, const std::vector<double> &datm, const std::vector<double> &dobs, int32 helflag, double mag, double azi_obj, double azi_sun, double azi_moon, double alt_moon);
  double swe_topo_arcus_visionis(double tjd_ut, const std::vector<double> &dgeo, const std::vector<double> &datm, const std::vector<double> &dobs, int32 helflag, double mag, double azi_obj, double alt_obj, double azi_sun, double azi_moon, double alt_moon);

  void swe_set_jpl_file(const std::string &fname);
  void swe_set_interpolate_nut(bool do_interpolate);
  double swe_get_tid_acc();
  void swe_set_tid_acc(double t_acc);
  void swe_set_delta_t_userdef(double dt);
  void swe_set_lapse_rate(double lapse_rate);
  void swe_set_astro_models(const std::string &samod, int32 iflag);
  std::string swe_get_astro_models(const std::string &samod, int32 iflag);

  double swe_deltat_ex(double tjd, int32 iflag);
  double swe_lmt_to_lat(double tjd_lmt, double geolon);
  double swe_lat_to_lmt(double tjd_lat, double geolon);
  double swe_sidtime0(double tjd_ut, double eps, double nut);
  std::map<std::string, double> swe_cotrans_sp(double longitude, double latitude, double distance, double longitudeSpeed, double latitudeSpeed, double distanceSpeed, double eps);
  double swe_refrac(double inalt, double atpress, double attemp, int32 calc_flag);
  std::vector<double> swe_refrac_extended(double inalt, double geoalt, double atpress, double attemp, double lapse_rate, int32 calc_flag);

  double swe_degnorm(double x);
  double swe_radnorm(double x);
  double swe_rad_midp(double x1, double x0);
  double swe_deg_midp(double x1, double x0);
  std::map<std::string, double> swe_split_deg(double ddeg, int32 roundflag);
  double swe_csnorm(double p);
  double swe_difcsn(double p1, double p2);
  double swe_difdegn(double p1, double p2);
  double swe_difcs2n(double p1, double p2);
  double swe_difdeg2n(double p1, double p2);
  double swe_difrad2n(double p1, double p2);
  double swe_csroundsec(double x);
  int32 swe_d2l(double x);
  int swe_day_of_week(double jd);
  std::string swe_cs2timestr(double t, int sep, bool suppressZero);
  std::string swe_cs2lonlatstr(double t, const std::string &pchar, const std::string &mchar);
  std::string swe_cs2degstr(double t);

  std::string getPath();
}

#endif /* SWISSEPH_H */
