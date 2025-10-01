#include <Wire.h>
bool debug = true;
String version = "v4.0.20250927";

// SERIAL variables
  String serialString;
  String replyString;
  byte busStatus;
  char device;
  uint8_t device_uint8;
  bool device_warning = false;
  bool device_warning_start = true;
  long device_warning_flick;
  long device_warning_time;
  bool started = false;
  bool to_device = false;
  bool ended = false;
  bool update = false;

// TIME COUNTING variables
  long pacemaker = 0; // ensure the same millis value is used thoughout the loop.
  long flush_time_start_value = 120;
  long meas_time_start_value = 240;

  long flush_time[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };

  long meas_time[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };

  // the tmp variants are used to temporarily
  // store new values when changing mid-run
  long flush_time_tmp[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };
  long meas_time_tmp[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };

  // Millis when the state started
  long seconds_start[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };
  // number of seconds left in the state, for the print
  long seconds_left[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };

// RELAY CONTROL variables
  int n_devices = 1;
  
  // current cycle for the relay
  long cycle[][4] =
  {
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
    {0, 0, 0, 0},
  };
  // Is this state a flush?
  bool flushing[][4] =
  {
    {true, true, true, true},
    {true, true, true, true},
    {true, true, true, true},
    {true, true, true, true},
  };
  // Is this relay permanently on?
  bool perm_on[][4] =
  {
    {true, true, true, true},
    {true, true, true, true},
    {true, true, true, true},
    {true, true, true, true},
  };
  // Is this relay permanently off?
  bool perm_off[][4] =
  {
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
  };
  // Is this relay in cycling mode?
  bool cycling[][4] =
  {
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
  };
  // Is it time to start a new phase?
  bool start_next[][4] =
  {
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
  };
  // Report relay is currently selected
  bool relay_selected[][4] =
  {
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
    {false, false, false, false},
  };

// MENU variables
  int menu_row = 1;
  int prev_menu_col = 1;
  int menu_col = 1;
  bool start_phases_menu = true;
  bool start_operators_menu = true;
  
  bool show_main_menu = true;
  int dev_to_show = 1;
  
  bool show_mode_menu = false;
  bool show_dur_menu = false;
  bool show_durmult_menu = false;

  // value changes
  bool value_changing = false;
  long value_changing_start = 0;
  long last_value_change = 0;

  // flush all
  bool all_flush_countdown = false;


  long msg_display_started;
  bool show_side_main_menu = true;
  bool show_side_phase_menu = false;
  bool init_leaving_sequence = false;
  bool changing_flush_times = false;
  bool changing_meas_times = false;
  bool reset_trigger = false;

// LCD variables
  #include <LCD-I2C.h>
  LCD_I2C lcd(0x27, 20, 4);
  // Custom characters
    // lcd.write(0x7E); // arrow ->
    // lcd.write(0x7F); // arrow <-
    byte w_zero[] = {
      B10001,
      B01110,
      B01100,
      B01010,
      B00110,
      B01110,
      B10001,
      B11111
    };
    byte w_one[] = {
      B11011,
      B10011,
      B11011,
      B11011,
      B11011,
      B11011,
      B10001,
      B11111
    };
    byte w_two[] = {
      B10001,
      B01110,
      B11110,
      B11101,
      B11011,
      B10111,
      B00000,
      B11111
    };
    byte w_three[] = {
      B00000,
      B11101,
      B11011,
      B11101,
      B11110,
      B01110,
      B10001,
      B11111
    };
    byte w_four[] = {
      B11101,
      B11001,
      B10101,
      B01101,
      B00000,
      B11101,
      B11101,
      B11111
    };
    byte w_C[] = {
      B10001,
      B01110,
      B01111,
      B01111,
      B01111,
      B01110,
      B10001,
      B11111
    };
    byte w_F[] = {
      B00000,
      B01111,
      B01111,
      B00001,
      B01111,
      B01111,
      B01111,
      B11111
    };
    byte w_M[] = {
      B01110,
      B00100,
      B01010,
      B01010,
      B01110,
      B01110,
      B01110,
      B11111
    };

    // byte box_empty[] = {
    //   B00000,
    //   B11011,
    //   B10001,
    //   B10001,
    //   B10001,
    //   B10001,
    //   B11011,
    //   B00000
    // };
    // byte box_ticked[] = {
    //   B00000,
    //   B11011,
    //   B11111,
    //   B11111,
    //   B11111,
    //   B11111,
    //   B11011,
    //   B00000
    // };

// PIN variables
  // 1 pin for select/ok
  // 4 pins for up down left right
  // 4 pins to select next, cycle, perm on, perm off.
  // 1 pin for emergency flush all.
  const int ok_pin = 0; // ok
  const int up_pin = 1; // up
  const int dn_pin = 2; // down
  const int le_pin = 3; // left
  const int ri_pin = 4; // right
  const int nx_pin = 5; // next phase selected
  const int cy_pin = 6; // cycle selected
  const int fl_pin = 7; // perm flush selected
  const int me_pin = 8; // perm meas selected
  const int fa_pin = 9; // flush all
  // NOTE: IF these are changed to something that does not start at 0, the
  // btn_ variables will need to be changed!

// button variables
  bool btn_pressed[10] = {
    false, false, false, false, false, 
    false, false, false, false, false,
  };
  bool btn_held[10] = {
    false, false, false, false, false, 
    false, false, false, false, false,
  };
  long btn_press_started[10] = {
    0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
  };
  long value_changing_start;
  long last_value_change;

void setup()
{
  Wire.begin();
  Serial.begin(9600);
  delay(100);

  // initiate the pins
    pinMode(ok_pin, INPUT_PULLUP); // ok
    pinMode(up_pin, INPUT_PULLUP); // up
    pinMode(dn_pin, INPUT_PULLUP); // down
    pinMode(le_pin, INPUT_PULLUP); // left
    pinMode(ri_pin, INPUT_PULLUP); // right
    pinMode(nx_pin, INPUT_PULLUP); // next phase selected
    pinMode(cy_pin, INPUT_PULLUP); // cycle selected
    pinMode(fl_pin, INPUT_PULLUP); // perm flush selected
    pinMode(me_pin, INPUT_PULLUP); // perm meas selected
    pinMode(fa_pin, INPUT_PULLUP); // flush all

  // Start LCD
    Wire1.begin();
    lcd.begin(&Wire1); //initialize the lcd
    lcd.display(); //initialize the lcd
    lcd.backlight(); //open the backlight
    lcd.noBlink(); // disable blinking cursor (usually default)
    // custom characters
    lcd.createChar(0, i_zero);
    lcd.createChar(1, i_one);
    lcd.createChar(2, i_two);
    lcd.createChar(3, i_three);
    lcd.createChar(4, i_four);
    lcd.createChar(5, i_C);
    lcd.createChar(6, i_F);
    lcd.createChar(7, i_M);

  // STARTUP
    //   01234567890123456789
    // 0|     =[ ><> ]=      
    // 1|  Flush controller  
    // 2|   hugoflavio.com   
    // 3|    v.4.20250924    
    lcd.setCursor(0, 0);
    lcd.print("     =[ ><> ]=      ");
    lcd.setCursor(0, 1);
    lcd.print("  Flush controller  ");
    lcd.setCursor(0, 2);
    lcd.print("   hugoflavio.com   ");
    lcd.setCursor(0, 3);
    lcd.print("   ");
    lcd.print(version);
    delay(1500);

    // Number of devices to use
    lcd.clear();
    while (start_operators_menu) {
      operator_menu();
      check_btn_status();
    }      
    menu_row = 1;
    menu_col = 1;

    // Default phase duration
    lcd.clear();
    while (start_phases_menu) {
      default_phase_menu();
      check_btn_status();
    }
    menu_row = 1;
    menu_col = 1;

    // transfer start values to each relay variable
    reset_cycling_variables();
    reset_cycle_duration();

    // Number of devices connected
    //   01234567890123456789
    // 0|      All set.                   
    // 1|    Starting in     
    // 2|  permanent flush.   
    // 3|                     

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("      All set.      ");
    lcd.setCursor(0, 1);
    lcd.print("    Starting in     ");
    lcd.setCursor(0, 2);
    lcd.print("  permanent flush.  ");
   
    delay(2000);
   
    lcd.clear();
    Serial.print("M: Setup complete. Version: ");
    Serial.print(version);
    Serial.println(". Starting loop.");
    Serial.println("Run data:");
    Serial.println("time\tchamber\tphase\tcycle\tstate");
}

void loop()
{
  // Reset show_menus at the start of every loop.
    show_menus = true;
  // pacemaker for this iteration
    pacemaker = millis()/1000;
    // Dividing millis by 1000 truncates to seconds.
    // even 1999 becomes 1.

  // PROCESS SERIAL
    device = ' ';
    serialString = "";
    started = false;
    ended = false;
    update = false;

    if (Serial.available() > 0) {
      read_serial();
    }
    if (update) {
      check_serial();
    }
    if (update) {
      process_serial();
    }

  // EMERGENCY FLUSH ALL
    // device warning takes precedence over flush message
    if (btn_held[em_pin] & !device_warning) { // TODO THIS WILL BREAK THE FLUSH ALL
      all_to_flush();
      show_menus = false;
    } else {
      if (all_to_flush_countdown) {
        all_flush_countdown = false;
        all_to_flush_done = false;
      }
    }

  // RESET CONTROLLER PHASES
    if (reset_trigger) {
      reset_controller();
      show_menus = false;
    }

  // ISSUE DEVICE WARNING
    if (device_warning) {
      issue_device_warning()
      show_menus = false;
      if (button_held[ok_btn]) {
        device_warning = false;
      }
    }

  // next come all the menus
    if (show_menus) {
      if (show_main_menu) {
        print_main_menu();
      }

      if (!jump_loop & show_mode_menu) {

void print_mode_menu()
{
  // Mode menu
  //   01234567890123456789
  // 0|>01 1C 2C 3C 4C|All
  // 1| 02 1C 2C 3C 4C|None
  // 2| 03 1C 2C 3C 4C|Exit
  // 3| 04 1C 2C 3C 4C|    


  prev_menu_col = menu_col;
  menu_col = change_value(menu_col, le_pin, ri_pin, 1, 1, 1, 6);

  // to start, pick device to show. Either what was being shown
  // before, or something new if we're on column 1 of the menu
    if (menu_col < 6) {
      menu_row = change_value(menu_row, dn_pin, up_pin, 1, 1,
                              1, n_devices);
    } else {
      // send row back to 1 if we just went to the right side
      if (prev_menu_col != 6) {
        menu_row = 1;
      } else {
        menu_row = change_value(menu_row, dn_pin, up_pin, 1, 1,
                                1, 3);
      }
    }

  // print device numbers
   // on which page of 4 are we?
    dev_to_show_multiplier = (menu_row / 4) + 1;
    // for the four devices displayed
    for (i = 0; i < 4; i++) {
      int d = 4 * (dev_to_show_multiplier - 1) + i + 1;
      // if this device exists
      if (d <= n_devices) {
        // print device number
        lcd.setCursor(1, i);
        lcd.print(pad_value(d, " ", 2));
        // print pump selections
        for (j = 0; j < 4; j++) {
          lcd.setCursor(4 + (j * 3), i);
          if (relay_selected[d][j]) {
            lcd.write(j + 1); // white on black
            if (cycling[d][j]) {
              lcd.write(5) // white on black C
            }
            if (flushing[d][j]) {
              lcd.write(6) // white on black F
            }
            if (cycling[d][j]) {
              lcd.write(7) // white on black M
            }
          } else {
            lcd.print(j + 1); // black on white
            if (cycling[d][j]) {
              lcd.print("C") // black on white C
            }
            if (flushing[d][j]) {
              lcd.print("F") // black on white F
            }
            if (cycling[d][j]) {
              lcd.print("M") // black on white M
            }
          }
        }
      } else {
        // clear device number
        lcd.setCursor(1, i);
        lcd.print("  ");
        // clear pump numbers and states
        for (j = 0; j < 4; j++) {
          lcd.setCursor(4 + (j * 3), i);
          lcd.print("  ");
        }
      }
    }

    lcd.setCursor(1, 2);
    if (3 * dev_to_show_multiplier <= n_devices) {
      lcd.print(pad_value(3 * dev_to_show_multiplier, " ", 2));
    } else {
      lcd.print("  ");
    }

    lcd.setCursor(1, 3);
    if (4 * dev_to_show_multiplier <= n_devices) {
      lcd.print(pad_value(4 * dev_to_show_multiplier, " ", 2));
    } else {
      lcd.print("  ");
    }




  // print position tracker for device/pumps
    for (x = 0; x < 5; x++) {
      for (y = 0; y < 4; y++) {
        lcd.setCursor(x * 3; y); // x * 3 = 0, 3, 6, 9, 12
        if (x == (menu_col - 1) & y == (menu_row - 1)) {
          lcd.write(0x7E);
        } else {
          lcd.print(" ");
        }
      }
    }

  // print central segment for each pump
    for (i = 0; i < 4; i++) {
      // print vertical line and pump number
      lcd.setCursor(i, 3);
      lcd.print("|");
      lcd.print(i + 1);
      lcd.print(" ");
      // print phase for each pump
      if (flushing[dev_to_show][i]) {
        lcd.print("F");
      } else {
        lcd.print("M");
      }
      if (cycle[dev_to_show][i] > 999) {
        lcd.print("OVR");
      } else {
        lcd.print(pad_value(cycle[dev_to_show][i], "0", 3));
      }
      // print space between phase and cycle
      lcd.print(" ");
      // print time left in phase
      if (cycling[dev_to_show][i]) {
        if (seconds_left[dev_to_show][i] > 999) {
          lcd.print("OVR");
        } else {
          lcd.print(pad_value(seconds_left[dev_to_show][i], "0", 3));
        }
      } else {
        lcd.print("INF");
      }
      // print vertical devided to right options
      lcd.print("|");
    }
  // print right side options
    lcd.setCursor(0, 16);
    lcd.print("Mode");
    lcd.setCursor(1, 16);
    lcd.print("Dur.");
    lcd.setCursor(2, 16);
    lcd.print("Rset");
    lcd.setCursor(3, 16);
    lcd.print("    ");
  // activate right side options if we're on col 2
    if (menu_col == 2) {
      lcd.setCursor(0, 15);
      if (menu_row == 1) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          show_mode_menu = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
      lcd.setCursor(1, 15);
      if (menu_row == 2) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          show_dur_menu = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
      lcd.setCursor(2, 15);
      if (menu_row == 3) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          reset_trigger = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
    }



    if (menu_col == 6) {
      lcd.setCursor(16, menu_row - 1);
      lcd.blink();
    } else {
      lcd.noBlink();
    }
  // done

}
      }

      if (!jump_loop & show_dur_menu) {
        // Duration menu
        //   01234567890123456789
        // 0|>01|1M000F000|  Mult
        // 1| 02|2M000F000|  None
        // 2| 03|3M000F000|  Exit
        // 3| 04|4M0000F0000| 
      }

      if (!jump_loop & show_durmult_menu) {
        // Duration multiple menu
        //   01234567890123456789
        // 0| 01: 1 2 3 4 | M000
        // 1| 02: 1 2 3 4 | F000
        // 2| 03: 1 2 3 4 | Save
        // 3| 04: 1 2 3 4 | Abrt
      }
    }


  if (update) {
    update_operator();
  }
}

void read_serial()
{
  Serial.print("M: Received serial: ");
  while (Serial.available()) {
    char c = Serial.read();
    Serial.print(c);
    if (!started & c == '<') {
      // Serial.println("found <");
      started = true;
      to_device = true;
      continue;
    }
    if (started & c == '>') {
      // Serial.println("found >");
      started = false;
      ended = true;
      update = true;
      break; // process this pack of information before bringing more in.
    }
    if (started) {
      if (c == '-') {
        // Serial.println("found - after <");
        to_device = false;
      } else {
        if (to_device) {
          device =+ c;
        } else {
          serialString += c;
        }
      }
    }
  }
  Serial.println();
}

void check_serial()
{
  if (device == ' ') {
    Serial.print("Error: Device not recognized! Ignoring.");
    serialString = "";
    update = false;
  }

  if (update & !isdigit(device)) {
    Serial.print("Error: Device not recognized! Ignoring.");
    device = ' ';
    serialString = "";
    update = false;
  }

  if (update & device > n_devices) {
    Serial.print("Error: Device index too high! Ignoring.");
    device = ' ';
    serialString = "";
    update = false;
  }

  if (update & device < 1) {
    Serial.print("Error: Device index too low! Ignoring.");
    device = ' ';
    serialString = "";
    update = false;
  }

  if (update & serialString == "") {
    Serial.print("Error: serialString is empty! Ignoring");
    device = ' ';
    update = false;
  }
  if (update & serialString.length() != 4) {
    Serial.print("Error: serialString is wrong length! Ignoring");
    device = ' ';
    serialString = "";
    update = false;
  }
}

void process_serial()
{
  // useful note: subtracting the input by character
  // '0' turns the input to numeric

  for (int i = 0; i < 4; i++) {
    if (serialString.at(i) == "N") {
      if (cycling[device][i]) {
        start_next[device][i] = true;
      } else {
        Serial.print("M: ");
        Serial.print(device);
        Serial.print("-");
        Serial.println(i);
        Serial.print(" is not cycling at the moment.");
        Serial.println(" Ignoring request for next phase.");
      }
    }
    if (serialString.at(i) == "F") {
      if (perm_on[device][i]) {
        Serial.print("M: ");
        Serial.print(device);
        Serial.print("-");
        Serial.println(i);
        Serial.println(" is already in permanent flush.");
      } else {
        if (!flushing[device][i]) {
          start_next[device][i] = true;
        }
        perm_on[device][i] = true;
        perm_off[device][i] = false;
        cycling[device][i] = false;
      }
    }
    if (serialString.at(i) == "C") {
      if (cycling[device][i]) {
        Serial.print("M: ");
        Serial.print(device);
        Serial.print("-");
        Serial.println(i);
        Serial.println(" is already in cycling.");
      } else {
        perm_on[device][i] = false;
        perm_off[device][i] = false;
        cycling[device][i] = true;
        start_next[device][i] = true;
      }
    }
  }
}

void update_operator(char d, String pkg)
{
  d_uint8 = (uint8_t)atoi(d);

  Serial.print("Sending ");
  Serial.print(pkg);
  Serial.print(" to device ");
  Serial.println(d);

  Wire.beginTransmission(d_uint8);
  Wire.write(serialString.c_str());
  busStatus = Wire.endTransmission();
  if(busStatus != 0) {
      Serial.print("Error: I2C Bus communication problem with device ");
      Serial.println(d);

  }
  update = false;
  serialString = "";
  device = ' ';
  delay(50);

  Wire.requestFrom(device_uint8, 4);
  replyString = "";
  while (Wire.available()) {
    char c = Wire.read();
    replyString += c;
  }
  Serial.print("Received: ");
  Serial.println(replyString);
}

bool press_btn(int btn) {
  if (digitalRead(btn) == LOW) {
    delay(50);
    if (digitalRead(btn) == LOW) {
      return true;
    } else {
      return false;
    }
  } else {
    return false;
  }
}

void check_btn_status()
{
  for (int i = 0; i < btn_pressed.length(); i++) {
    if (!btn_pressed[i] && !btn_held[i]) {
      if (digitalRead(i) == LOW) {
        btn_pressed[i] = true;
        btn_press_started[i] = millis();
      }
      continue;
    }

    if (btn_pressed[i] && !btn_held[i]) {
      if (digitalRead(i) == LOW) {
        btn_pressed[i] = false;
        btn_held[i] = true;
      } else {
        btn_pressed[i] = false;
      }
      continue;
    }

    if (btn_held[i]) {
      if (digitalRead(i) == HIGH) {
        btn_held[i] = false;
      }
      continue;
    }
  }
}

void operators_menu()
{
  //   01234567890123456789
  // 0|                    
  // 1|How many operators?
  // 2|       > 1     
  // 3|             Confirm
  lcd.setCursor(0, 1);
  lcd.print("How many operators?");
  lcd.setCursor(8, 1)
  lcd.print(pad_value(n_devices, " ", 2));
  lcd.setCursor(13, 3);
  lcd.print("Confirm");

  menu_row = change_value(menu_row, dn_pin, up_pin, 1, 1, 1, 2);

  if (menu_row == 1) {
    // row 1
    lcd.setCursor(7, 2);
    lcd.write(0x7E);
    lcd.setCursor(12, 3);
    lcd.print(" ");

    n_devices = change_value(n_devices, 
                             le_pin, ri_pin, 
                             1, 1, 1, 24);
    if (press_btn(ok_pin)) {
      menu_row = 2;
    }
  }
  if (menu_row == 2) {
    lcd.setCursor(7, 2);
    lcd.print(" ");
    lcd.setCursor(12, 3);
    lcd.write(0x7E);

    if (press_btn(ok_pin)) {
      start_operators_menu = false;
    }
  }
}

void default_phases_menu()
{
  //   01234567890123456789
  // 0|Default phase length 
  // 1|   >Flush 0000s     
  // 2|    Meas. 0000s     
  // 3|             Confirm
  lcd.setCursor(0, 0);
  lcd.print("Default phase length");
  lcd.setCursor(4, 1);
  lcd.print("Flush ");
  lcd.setCursor(10, 1);
  lcd.print(pad_value(flush_time_start_value, " ", 4));
  lcd.setCursor(14, 1);
  lcd.print("s     ");
  lcd.setCursor(4, 2);
  lcd.print("Meas. ");
  lcd.setCursor(10, 2);
  lcd.print(pad_value(meas_time_start_value, " ", 4));
  lcd.setCursor(14, 2);
  lcd.print("s     ");
  lcd.setCursor(13, 3);
  lcd.print("Confirm");

  menu_row = change_value(menu_row, dn_pin, up_pin, 1, 1, 1, 3);

  if (menu_row == 1) {
    // row 1
    lcd.setCursor(3, 1);
    lcd.write(0x7E);
    lcd.setCursor(3, 2);
    lcd.print(" ");
    lcd.setCursor(12, 3);
    lcd.print(" ");

    flush_time_start_value = change_value(flush_time_start_value, 
                                          le_pin, ri_pin, 
                                          1, 5, 10, 9999);
    if (press_btn(ok_pin)) {
      menu_row = 3;
    }
  }
  if (menu_row == 2) {
    lcd.setCursor(3, 1);
    lcd.print(" ");
    lcd.setCursor(3, 2);
    lcd.write(0x7E);
    lcd.setCursor(12, 3);
    lcd.print(" ");

    meas_time_start_value = change_value(meas_time_start_value, 
                                         le_pin, ri_pin, 
                                         1, 5, 10, 9999);

    if (press_btn(ok_pin)) {
      menu_row = 3;
    }
  }
  if (menu_row = 3) {
    lcd.setCursor(3, 1);
    lcd.print(" ");
    lcd.setCursor(3, 2);
    lcd.print(" ");
    lcd.setCursor(12, 3);
    lcd.write(0x7E);

    if (press_btn(ok_pin)) {
      start_phases_menu = false;
    }
  }
}

void reset_cycling_variables()
{
  for (int d = 0; d < n_devices; d++) {
    for (int i = 0; i < 4; i++) {
      seconds_start[d][i] = 0;
      seconds_left[d][i] = 0;
      cycle[d][i] = 0;
      flushing[d][i] = true;
      perm_on[d][i] = true;
      perm_off[d][i] = false;
      cycling[d][i] = false;
      start_next[d][i] = false;
      relay_selected[d][i] = false;
    }
  }
}

void reset_cycle_duration()
{
  for (int d = 0; d < n_devices; d++) {
    for (int i = 0; i < 4; i++) {
      flush_time[d][i] = flush_time_start_value;
      flush_time_tmp[d][i] = flush_time_start_value;
      meas_time[d][i] = meas_time_start_value;
      meas_time_tmp[d][i] = meas_time_start_value;
    }
  }
}

String pad_value(int value, String pad, int length)
{
  String output = String(value);
  if (length > 1 && value < 10) {
    output = pad + output;
  }
  if (length > 2 && value < 100) {
    output = pad + output;
  }
  if (length > 3 && value < 1000) {
    output = pad + output;
  }
  return(output);
}

int change_value(int value, int pin_dn, int pin_up,
                 int step = 1, int step_mult = 5,
                 int min_allowed = 1, int max_allowed,
                 bool ends_meet = true)
{
  if (btn_held[pin_dn] | btn_held[pin_up]) {
    if (!value_changing) {
      value_changing = true;
      value_changing_start = millis();
      last_value_change = 0;
    }
    if (millis() - value_changing_time < 1000) {
      if (millis() - last_value_change > 250) {
        if (btn_held[pin_dn]) {
          value = value - step;
        }
        if (btn_held[pin_up]) {
          value = value + step;
        }
        last_value_change = millis();
      }
    }
    if (millis() - value_changing_start > 1000 && 
        millis() - value_changing_start < 3000) {
      if (millis() - last_value_change > 100) {
        if (btn_held[pin_dn]) {
          value = value - step;
        }
        if (btn_held[pin_up]) {
          value = value + step;
        }
        last_value_change = millis();
      }
    }
    if (millis() - value_changing_start > 3000) {
      if (millis() - last_value_change > 100) {
        if (btn_held[pin_dn]) {
          value = value - (step * step_mult);
        }
        if (btn_held[pin_up]) {
          value = value + (step * step_mult);
        }
        last_value_change = millis();
      }
    }
    if (value < min_allowed) {
      if (ends_meet) {
        value = max_allowed;
      } else {
        value = min_allowed;
      }
    }
    if (value > max_allowed) {
      if (ends_meet) {
        value = min_allowed;
      } else {
        value = max_allowed;
      }
    }
  } else {
    value_changing = false;
  }
  return value;
}

void reset_screen() {
  if (btn_held[ok_pin] && millis() - btn_press_started[ok_pin] > 5000) {
    Wire1.begin();
    lcd.begin(&Wire1); //initialize the lcd
    lcd.display(); //initialize the lcd
    lcd.backlight(); //open the backlight
    lcd.clear();
    lcd.setCursor(6, 1);
    lcd.print("DISPLAY");
    lcd.setCursor(5, 2);
    lcd.print("RESTARTED");
    delay(1000);
    lcd.clear();
  }
}

void all_to_flush() {
  if (!all_flush_countdown) {
    all_flush_countdown = true;
    //   01234567890123456789
    // 0| FLUSH BTN PRESSED. 
    // 1|  Switching all to  
    // 2|   perm flush in    
    // 3|    3.. 2.. 1..     
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(" FLUSH BTN PRESSED. ");
    lcd.setCursor(0, 1);
    lcd.print("  Switching all to  ");
    lcd.setCursor(0, 2);
    lcd.print("   perm flush in    ");
    lcd.setCursor(0, 3);
    lcd.print("    3.. ");
  }

  if (!all_to_flush_done &&
      millis() - btn_press_started[em_pin] > 1000) {
    lcd.setCursor(0, 3);
    lcd.print("    3.. 2..");
  }
  if (!all_to_flush_done &&
      millis() - btn_press_started[em_pin] > 2000 &&
      millis() - btn_press_started[em_pin] <= 3000) {
    lcd.setCursor(0, 3);
    lcd.print("    3.. 2.. 1..");
  }
  if (!all_to_flush_done &&
      millis() - btn_press_started[em_pin] > 3000) {

    for (int d = 0; d < n_devices; d++) {
      for (int i = 0; i < 4; i++) {
        if (!flushing[d][i]) {
          start_next[d][i] = true;
        }
        perm_on[d][i] = true;
        perm_off[d][i] = false;
        cycling[d][i] = false;
        relay_selected[d][i] = false;
      }
    }

    //   01234567890123456789
    // 0| FLUSH BTN PRESSED.
    // 1| All pumps switched
    // 2| to permanent flush.
    // 3| (reset btn to exit)

    lcd.setCursor(0, 1);
    lcd.print(" All pumps switched");
    lcd.setCursor(0, 2);
    lcd.print(" to permanent flush.");
    lcd.setCursor(0, 3);
    lcd.print(" (reset btn to exit)");

    all_to_flush_done = true;
  }
}


void reset_controller() {
  //   01234567890123456789
  // 0|Resetting will make 
  // 1|cycles return to F0.
  // 2|Proceed with reset? 
  // 3|     No     Yes     
  lcd.setCursor(0, 0);
  lcd.print("Resetting will make ");
  lcd.setCursor(0, 1);
  lcd.print("cycles return to F0.");
  lcd.setCursor(0, 2);
  lcd.print("Proceed with reset? ");
  lcd.setCursor(0, 3);
  lcd.print("     No     Yes     ");

  menu_col = change_value(menu_row, le_pin, ri_pin, 1, 1, 1, 2);

  if (menu_col == 1) {
    lcd.setCursor(4, 3);
    lcd.write(0x7E);
    lcd.setCursor(11, 3);
    lcd.print(" ");
    if (btn_pressed[ok_pin]) {
      lcd.clear();
      reset_trigger = false;
    }
  }
  if (menu_col == 2) {
    lcd.setCursor(4, 3);
    lcd.print(" ");
    lcd.setCursor(11, 3);
    lcd.write(0x7E);
    if (btn_pressed[ok_pin]) {

      reset_cycling_variables()

      menu_col = 1;
      Serial.println("RESTARTING");
      Serial.println("time\tchamber\tphase\tcycle\tstate");
      lcd.clear();
      lcd.setCursor(6, 1);
      lcd.print("SYSTEM");
      lcd.setCursor(5, 2);
      lcd.print("RESTARTED");
      delay(2000); // only place where loop delay is ok.
      lcd.clear();
      reset_trigger = false;
    }
  }
}

void issue_device_warning()
{
  //   01234567890123456789
  // 0|  !!! WARNING !!!   
  // 1|     Device  x      
  // 2|  did not respond   
  // 3|    to command!!    
  if (device_warning_start) {
    device_warning_time = millis();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("  !!! WARNING !!!   ");
    lcd.setCursor(0, 1);
    lcd.print("     Device ");
    lcd.print(pad_value(device, " ", 2));
    lcd.print("      ");
    lcd.setCursor(0, 2);
    lcd.print("  did not respond   ");
    lcd.setCursor(0, 3);
    lcd.print("    to command!!    ");
  }
  if (millis() - device_warning_time > 250) {
    lcd.setCursor(0, 0);
    if (device_warning_flick) {
      lcd.setCursor(0, 0);
      lcd.print("                    ");  
    } else {
      lcd.setCursor(0, 0);
      lcd.print("  !!! WARNING !!!   ");
    }
  }
}

void print_main_menu()
{
  // Main menu
  //   01234567890123456789
  // 0|>01|1 F000 000| Mode
  // 1| 02|2 F000 000| Dur.
  // 2| 03|3 F000 000| Rset
  // 3| 04|4 F000 000|

  prev_menu_col = menu_col;
  menu_col = change_value(menu_col, le_pin, ri_pin, 1, 1, 1, 2);

  // to start, pick device to show. Either what was being shown
  // before, or something new if we're on column 1 of the menu
    if (menu_col == 1) {
      menu_row = change_value(dev_to_show, dn_pin, up_pin, 1, 1,
                              1, n_devices);
      dev_to_show = menu_row;
    } else {
      // send row back to 1 if we just went to the right side
      if (prev_menu_col != 2) {
        menu_row = 1;
      } else {
        menu_row = change_value(menu_row, dn_pin, up_pin, 1, 1,
                                1, 3);
      }
    }

  // print device numbers
    // how many pages of 4 are there?
    dev_to_show_multiplier = (dev_to_show / 4) + 1;
    // row 1 always exists
    lcd.setCursor(1, 0);
    lcd.print(pad_value(1 * dev_to_show_multiplier, " ", 2));

    lcd.setCursor(1, 1);
    if (2 * dev_to_show_multiplier <= n_devices) {
      lcd.print(pad_value(2 * dev_to_show_multiplier, " ", 2));
    } else {
      lcd.print("  ");
    }

    lcd.setCursor(1, 2);
    if (3 * dev_to_show_multiplier <= n_devices) {
      lcd.print(pad_value(3 * dev_to_show_multiplier, " ", 2));
    } else {
      lcd.print("  ");
    }

    lcd.setCursor(1, 3);
    if (4 * dev_to_show_multiplier <= n_devices) {
      lcd.print(pad_value(4 * dev_to_show_multiplier, " ", 2));
    } else {
      lcd.print("  ");
    }
  // print position tracker
    lcd.setCursor(0, (dev_to_show / 4));
    if (menu_col == 1) {
      lcd.write(0x7E);
    } else {
      lcd.write("-"); // alternatively, blink the cursor?
    }
  // print central segment for each pump
    for (i = 0; i < 4; i++) {
      // print vertical line and pump number
      lcd.setCursor(i, 3);
      lcd.print("|");
      lcd.print(i + 1);
      lcd.print(" ");
      // print phase for each pump
      if (flushing[dev_to_show][i]) {
        lcd.print("F");
      } else {
        lcd.print("M");
      }
      if (cycle[dev_to_show][i] > 999) {
        lcd.print("OVR");
      } else {
        lcd.print(pad_value(cycle[dev_to_show][i], "0", 3));
      }
      // print space between phase and cycle
      lcd.print(" ");
      // print time left in phase
      if (cycling[dev_to_show][i]) {
        if (seconds_left[dev_to_show][i] > 999) {
          lcd.print("OVR");
        } else {
          lcd.print(pad_value(seconds_left[dev_to_show][i], "0", 3));
        }
      } else {
        lcd.print("INF");
      }
      // print vertical devided to right options
      lcd.print("|");
    }
  // print right side options
    lcd.setCursor(0, 16);
    lcd.print("Mode");
    lcd.setCursor(1, 16);
    lcd.print("Dur.");
    lcd.setCursor(2, 16);
    lcd.print("Rset");
    lcd.setCursor(3, 16);
    lcd.print("    ");
  // activate right side options if we're on col 2
    if (menu_col == 2) {
      lcd.setCursor(0, 15);
      if (menu_row == 1) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          show_mode_menu = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
      lcd.setCursor(1, 15);
      if (menu_row == 2) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          show_dur_menu = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
      lcd.setCursor(2, 15);
      if (menu_row == 3) {
        lcd.write(0x7E);
        if (btn_held[ok_pin]) {
          reset_trigger = true;
          show_main_menu = false;
          menu_col = 1;
          menu_row = 1;
          jump_loop = true;
        }
      } else {
        lcd.write(" ");
      }
    }
  // done
}