static String timeToStr(esphome::datetime::TimeEntity &t) {
  auto e = t.state_as_esptime();
  char buf[8];
  snprintf(buf, sizeof(buf), "%02d:%02d", e.hour, e.minute);
  return String(buf);
}
static void setTimeStr(esphome::datetime::TimeEntity &t, const String &v) {
  if (v.length() < 5) return;
  auto c = t.make_call();
  c.set_time(v.substring(0,2).toInt(), v.substring(3,5).toInt(), 0);
  c.perform();
}

class CustomUIHandler : public AsyncWebHandler {
public:
  bool canHandle(AsyncWebServerRequest *req) const override {
    String u = req->url();
    return u == "/" || u == "/api/state" || u == "/api/set" || u == "/api/reboot" || u == "/api/reset" || u == "/api/check_update";
  }

  void handleRequest(AsyncWebServerRequest *req) override {
    String u = req->url();
    if (u == "/") {
      req->send(200, "text/html", CUSTOM_UI, sizeof(CUSTOM_UI));
      return;
    }

    if (u == "/api/reboot") {
      req->send(200, "text/plain", "OK");
      delay(250);
      ESP.restart();
      return;
    }

    if (u == "/api/check_update") {
      id(ota_updater).update();
      req->send(200, "text/plain", "Checking GitHub...");
      return;
    }


    if (u == "/api/reset") {
      if (!LittleFS.begin()) { LittleFS.format(); LittleFS.begin(); }
      LittleFS.remove("/name.txt");

      auto c_lbl = id(device_label).make_call(); c_lbl.set_value("My Wake Clock"); c_lbl.perform();
      auto c_st = id(sleep_text).make_call(); c_st.set_value("Sleep"); c_st.perform();
      auto c_pt = id(play_text).make_call(); c_pt.set_value("Quiet"); c_pt.perform();
      auto c_at = id(awake_text).make_call(); c_at.set_value("Wake Up"); c_at.perform();

      auto c_sc = id(sleep_hex).make_call(); c_sc.set_value("#ff0000"); c_sc.perform();
      auto c_pc = id(play_hex).make_call(); c_pc.set_value("#ffff00"); c_pc.perform();
      auto c_ac = id(awake_hex).make_call(); c_ac.set_value("#00ff00"); c_ac.perform();

      auto c_sb = id(bri_sleep).make_call(); c_sb.set_value(50); c_sb.perform();
      auto c_pb = id(bri_play).make_call(); c_pb.set_value(75); c_pb.perform();
      auto c_ab = id(bri_awake).make_call(); c_ab.set_value(100); c_ab.perform();

      auto c_fo = id(force_override).make_call(); c_fo.set_option("Auto"); c_fo.perform();
      auto c_qp = id(quiet_playtime).make_call(); c_qp.set_option("30 mins"); c_qp.perform();
      auto c_tz = id(tz_select).make_call(); c_tz.set_option("Europe/London"); c_tz.perform();

      id(holiday_mode).turn_off();
      id(manual_dst).turn_off();
      id(manual_time_en).turn_off();
      id(use_12h).turn_off();
      id(show_day).turn_on();
      id(show_bar).turn_on();
      id(lights_out).turn_off();
      id(auto_update).turn_on();


      setTimeStr(id(mon_wake), "07:00"); setTimeStr(id(mon_bed), "19:30");
      setTimeStr(id(tue_wake), "07:00"); setTimeStr(id(tue_bed), "19:30");
      setTimeStr(id(wed_wake), "07:00"); setTimeStr(id(wed_bed), "19:30");
      setTimeStr(id(thu_wake), "07:00"); setTimeStr(id(thu_bed), "19:30");
      setTimeStr(id(fri_wake), "07:00"); setTimeStr(id(fri_bed), "20:00");
      setTimeStr(id(sat_wake), "07:30"); setTimeStr(id(sat_bed), "20:00");
      setTimeStr(id(sun_wake), "07:30"); setTimeStr(id(sun_bed), "19:30");
      setTimeStr(id(hol_wake), "08:00"); setTimeStr(id(hol_bed), "20:30");
      setTimeStr(id(manual_time), "07:00");

      esphome::global_preferences->sync();
      req->send(200, "text/plain", "OK");
      delay(300);
      ESP.restart();
      return;
    }


    if (u == "/api/state") {
      String j = "{";
      j += "\"fw_ver\":\"" FW_VERSION "\",";
      j += "\"live_status\":\"" + String(id(live_status_str).c_str()) + "\",";
      j += "\"live_bg\":\"" + String(id(live_bg_str).c_str()) + "\",";
      j += "\"live_state\":" + String(id(live_state_num)) + ",";
      j += "\"use_12h\":" + String(id(use_12h).state ? "true" : "false") + ",";
      j += "\"show_day\":" + String(id(show_day).state ? "true" : "false") + ",";
      j += "\"show_bar\":" + String(id(show_bar).state ? "true" : "false") + ",";
      j += "\"lights_out\":" + String(id(lights_out).state ? "true" : "false") + ",";
      j += "\"auto_update\":" + String(id(auto_update).state ? "true" : "false") + ",";
      j += "\"device_label\":\"" + String(id(device_label).state.c_str()) + "\",";
      j += "\"sleep_text\":\"" + String(id(sleep_text).state.c_str()) + "\",";
      j += "\"play_text\":\"" + String(id(play_text).state.c_str()) + "\",";
      j += "\"awake_text\":\"" + String(id(awake_text).state.c_str()) + "\",";
      j += "\"force_override\":\"" + String(id(force_override).current_option().c_str()) + "\",";
      j += "\"quiet_playtime\":\"" + String(id(quiet_playtime).current_option().c_str()) + "\",";
      j += "\"timezone\":\"" + String(id(tz_select).current_option().c_str()) + "\",";
      j += "\"holiday_mode\":" + String(id(holiday_mode).state ? "true" : "false") + ",";
      j += "\"manual_dst\":" + String(id(manual_dst).state ? "true" : "false") + ",";
      j += "\"manual_time_override\":" + String(id(manual_time_en).state ? "true" : "false") + ",";
      j += "\"monday_wake\":\"" + timeToStr(id(mon_wake)) + "\",\"monday_bed\":\"" + timeToStr(id(mon_bed)) + "\",";
      j += "\"tuesday_wake\":\"" + timeToStr(id(tue_wake)) + "\",\"tuesday_bed\":\"" + timeToStr(id(tue_bed)) + "\",";
      j += "\"wednesday_wake\":\"" + timeToStr(id(wed_wake)) + "\",\"wednesday_bed\":\"" + timeToStr(id(wed_bed)) + "\",";
      j += "\"thursday_wake\":\"" + timeToStr(id(thu_wake)) + "\",\"thursday_bed\":\"" + timeToStr(id(thu_bed)) + "\",";
      j += "\"friday_wake\":\"" + timeToStr(id(fri_wake)) + "\",\"friday_bed\":\"" + timeToStr(id(fri_bed)) + "\",";
      j += "\"saturday_wake\":\"" + timeToStr(id(sat_wake)) + "\",\"saturday_bed\":\"" + timeToStr(id(sat_bed)) + "\",";
      j += "\"sunday_wake\":\"" + timeToStr(id(sun_wake)) + "\",\"sunday_bed\":\"" + timeToStr(id(sun_bed)) + "\",";
      j += "\"holiday_wake\":\"" + timeToStr(id(hol_wake)) + "\",\"holiday_bed\":\"" + timeToStr(id(hol_bed)) + "\",";
      j += "\"manual_time\":\"" + timeToStr(id(manual_time)) + "\",";
      j += "\"sleep_colour\":\"" + String(id(sleep_hex).state.c_str()) + "\",";
      j += "\"quiet_play_colour\":\"" + String(id(play_hex).state.c_str()) + "\",";
      j += "\"awake_colour\":\"" + String(id(awake_hex).state.c_str()) + "\",";
      j += "\"sleep_brightness\":" + String((int)id(bri_sleep).state) + ",";
      j += "\"quiet_play_brightness\":" + String((int)id(bri_play).state) + ",";
      j += "\"awake_brightness\":" + String((int)id(bri_awake).state);
      j += "}";
      req->send(200, "application/json", j);
      return;
    }
    if (u == "/api/set" && req->hasParam("k") && req->hasParam("v")) {
      String k = req->getParam("k")->value();
      String v = req->getParam("v")->value();
            if (k == "device_label") {
        if (!LittleFS.begin()) { LittleFS.format(); LittleFS.begin(); }
        File f = LittleFS.open("/name.txt", "w");
        if (f) { f.print(v); f.close(); }
        auto c = id(device_label).make_call();
        c.set_value(v.c_str());
        c.perform();
      }

      else if (k == "sleep_text") { auto c = id(sleep_text).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "play_text") { auto c = id(play_text).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "awake_text") { auto c = id(awake_text).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "force_override") { auto c = id(force_override).make_call(); c.set_option(v.c_str()); c.perform(); }
      else if (k == "quiet_playtime") { auto c = id(quiet_playtime).make_call(); c.set_option(v.c_str()); c.perform(); }
      else if (k == "timezone") { auto c = id(tz_select).make_call(); c.set_option(v.c_str()); c.perform(); }
      else if (k == "holiday_mode") { if (v == "1") id(holiday_mode).turn_on(); else id(holiday_mode).turn_off(); }
      else if (k == "manual_dst") { if (v == "1") id(manual_dst).turn_on(); else id(manual_dst).turn_off(); }
      else if (k == "manual_time_override") { if (v == "1") id(manual_time_en).turn_on(); else id(manual_time_en).turn_off(); }
      else if (k == "use_12h") { if (v == "1") id(use_12h).turn_on(); else id(use_12h).turn_off(); }
      else if (k == "show_day") { if (v == "1") id(show_day).turn_on(); else id(show_day).turn_off(); }
      else if (k == "show_bar") { if (v == "1") id(show_bar).turn_on(); else id(show_bar).turn_off(); }
      else if (k == "lights_out") { if (v == "1") id(lights_out).turn_on(); else id(lights_out).turn_off(); }
      else if (k == "auto_update") { if (v == "1") id(auto_update).turn_on(); else id(auto_update).turn_off(); }
      else if (k == "monday_wake") setTimeStr(id(mon_wake), v);
      else if (k == "monday_bed") setTimeStr(id(mon_bed), v);
      else if (k == "tuesday_wake") setTimeStr(id(tue_wake), v);
      else if (k == "tuesday_bed") setTimeStr(id(tue_bed), v);
      else if (k == "wednesday_wake") setTimeStr(id(wed_wake), v);
      else if (k == "wednesday_bed") setTimeStr(id(wed_bed), v);
      else if (k == "thursday_wake") setTimeStr(id(thu_wake), v);
      else if (k == "thursday_bed") setTimeStr(id(thu_bed), v);
      else if (k == "friday_wake") setTimeStr(id(fri_wake), v);
      else if (k == "friday_bed") setTimeStr(id(fri_bed), v);
      else if (k == "saturday_wake") setTimeStr(id(sat_wake), v);
      else if (k == "saturday_bed") setTimeStr(id(sat_bed), v);
      else if (k == "sunday_wake") setTimeStr(id(sun_wake), v);
      else if (k == "sunday_bed") setTimeStr(id(sun_bed), v);
      else if (k == "holiday_wake") setTimeStr(id(hol_wake), v);
      else if (k == "holiday_bed") setTimeStr(id(hol_bed), v);
      else if (k == "manual_time") setTimeStr(id(manual_time), v);
      else if (k == "sleep_colour") { auto c = id(sleep_hex).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "quiet_play_colour") { auto c = id(play_hex).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "awake_colour") { auto c = id(awake_hex).make_call(); c.set_value(v.c_str()); c.perform(); }
      else if (k == "sleep_brightness") { auto c = id(bri_sleep).make_call(); c.set_value(v.toFloat()); c.perform(); }
      else if (k == "quiet_play_brightness") { auto c = id(bri_play).make_call(); c.set_value(v.toFloat()); c.perform(); }
      else if (k == "awake_brightness") { auto c = id(bri_awake).make_call(); c.set_value(v.toFloat()); c.perform(); }
      esphome::global_preferences->sync();
      id(smalltv_display).update();
      req->send(200, "text/plain", "OK");
    }
  }
};
