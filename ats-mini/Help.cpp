#include "Common.h"
#include "Themes.h"
#include "Draw.h"
#include "Help.h"

#define HELP_LEFT      8
#define HELP_WIDTH   304  // Text width on screen (pixels)
#define HELP_TOP      34  // First text row (pixels)
#define HELP_ROW      16  // Row height (pixels)
#define HELP_ROWS      7  // Text rows on screen

typedef struct
{
  const char *label;
  const char *text;
} HelpEntry;

// Looked up by the label in the menu, so the order does not matter.
// Printable ASCII only, and no longer than HELP_ROWS rows.
static const HelpEntry help[] =
{
  // Main menu
  {"Mode",         "How the signal is decoded. FM for the VHF band, AM for broadcasts on the other bands, LSB and USB for radio amateurs and utility stations."},
  {"Band",         "Pick a part of the dial: VHF for FM radio, MW for medium wave, and the shortwave bands by their wavelength. Each band remembers its last frequency."},
  {"Volume",       "Click to adjust the volume, from 0 to 63. While adjusting, hold for half a second to mute. Holding this option for half a second makes the main dial change the volume instead of the frequency."},
  {"VFO A/B",      "Two tuning slots, to jump between two frequencies. Click to switch to the other one. Hold for half a second to copy the current slot into the other."},
  {"Step",         "How far each click of the encoder moves the frequency. Large steps cross the band quickly, small ones tune in exactly."},
  {"Seek",         "Rotate to look for the next station, up or down. Hold for half a second to change between normal, schedule and Auto. Careful: rotating in Auto erases all the memories and fills them again."},
  {"Scan",         "Draws the signal strength (S) and the signal to noise ratio (N) around the current frequency, so stations show up as peaks. Rotate to tune, hold for half a second to scan again."},
  {"Memory",       "99 slots for your favorite frequencies. Rotate to move through them. Hold for half a second to store the current frequency in an empty slot, or to erase a used one."},
  {"Mem Scan",     "Goes through your stored memories by itself, skips the quiet ones and stays where there is a signal. Click to stop."},
  {"Auto Store",   "Finds the stations of this band and stores them in the memories. Add New fills the free slots. Replace erases the memories of this band first. FM and AM only."},
  {"Stations",     "The FM stations of your country, by province or state. Download the list first in Settings, Load Stations."},
  {"RDS AF",       "Other frequencies where the current FM station can be heard, as the station announces them. Useful when the signal is weak. Click one to tune it."},
  {"RDS EON",      "Other stations of the same group, as announced by the one you are listening to. Click one to see its frequencies."},
  {"PTY Search",   "Looks for an FM station by type of programme, such as News, Rock Music or Sport. Only finds stations that send their type over RDS."},
  {"DX Watch",     "Watches the FM band while you are not listening and warns you when a distant station appears. It uses a lot of battery, so plug the receiver in."},
  {"Squelch",      "Silences the speaker when the signal is weaker than the level you set, so you do not hear the noise between stations. Off lets everything through."},
  {"Bandwidth",    "How wide a slice of the band is heard. Wide sounds better, narrow removes the noise and the stations next to yours."},
  {"AGC/ATTN",     "AGC adjusts the sensitivity by itself, and suits most cases. If strong stations distort or appear where they should not, pick an attenuation level."},
  {"AVC",          "Automatic volume control for AM and SSB: sets how much weak stations are raised to sound as loud as strong ones. Lower it if the noise gets too loud."},
  {"SoftMute",     "Lowers the volume when an AM or SSB signal is very weak, so the noise bothers you less. Set it to 0 to hear weak stations better."},
  {"Settings",     "Display, clock, RDS, Wi-Fi, updates and everything else you do not change every day."},
  // Settings
  {"Brightness",   "How bright the display is. A lower level makes the battery last longer."},
  {"Date/Time",    "Sets the clock by hand, in UTC. Not needed if the receiver gets the time over Wi-Fi. Click for the next field, hold for half a second to save."},
  {"UTC Offset",   "Your time zone: the hours between your local time and UTC. It does not follow summer time, so change it when the clocks change."},
  {"Sleep Timer",  "Turns the display off after this many seconds without touching the encoder. The radio keeps playing. Off leaves the display on."},
  {"Sleep Mode",   "What the encoder does while the display is off. Locked ignores it, Unlocked still tunes, and CPU Sleep saves the most battery but turns Wi-Fi off."},
  {"Off Timer",    "Turns the receiver off after the time you set, to fall asleep with the radio on. Careful: holding this option for half a second turns it off right away."},
  {"Theme",        "The colors of the display. You can make your own on the Themes page of the web interface."},
  {"UI Layout",    "How the main screen is arranged: Default shows the tuning scale, S-Meter shows large signal meters."},
  {"Zoom Menu",    "Shows the selected option in large letters in the middle of the screen, so the menus are easier to read."},
  {"Scroll Dir.",  "Which way the menus move when you rotate the encoder."},
  {"Enc. Accel.",  "Moves further when you rotate the encoder quickly. Turn it off if you prefer every click to move the same."},
  {"RDS",          "What to show of the data that FM stations send: name (PS), clock (CT), text (RT) and type (PTY). ALL shows everything, and ALL+AF also moves to a stronger frequency of the station."},
  {"FM Stereo",    "Auto plays in stereo when the signal is good enough. Mono removes much of the hiss of weak stations."},
  {"FM Region",    "Matches the treble to the FM stations of your region. Pick US in the Americas, and EU/JP/AU almost anywhere else."},
  {"DX Mode",      "Makes distant stations easier to hear: weak signals are not lowered, FM changes to mono sooner and the searches stop on weaker stations. Expect more noise."},
  {"Capacitor",    "Tunes the antenna input by itself on medium wave and 160 m. It only helps on receivers without a high impedance (Hi-Z) input."},
  {"Amp Class",    "How the speaker amplifier works. AB is cleaner. D uses less battery, but may add noise on weak stations."},
  {"Speaker",      "Turns the speaker off by hand, if it keeps playing with headphones plugged in. If the headphones go silent too, turn it back on."},
  {"Calibration",  "Corrects the frequency in LSB and USB, if voices sound too high or too low on the right frequency. Saved for each band and mode."},
  {"DSP Patches",  "Changes how the radio chip handles AM and SSB, with files you upload from the web interface. Leave it on Default if in doubt."},
  {"Load EiBi",    "Downloads the EiBi schedule, which names the shortwave stations on the air at each time. Needs Wi-Fi with internet."},
  {"Load Stations", "Downloads the list of FM stations of a country, to browse them and see their names without RDS. Needs Wi-Fi with internet."},
  {"Update FW",    "Looks for a new firmware and installs it over Wi-Fi. Previous FW goes back to the one you had before."},
  {"USB Port",     "Lets a computer control the radio over the USB cable. Pick the protocol your program needs, or Off if you do not use one."},
  {"TCP Port",     "Lets a computer control the radio over the network. Pick the protocol your program needs. Wi-Fi has to be on too."},
  {"Bluetooth",    "Lets a phone or a computer control the radio without cables. HID is for Bluetooth remotes and keyboards that control the receiver."},
  {"Wi-Fi",        "AP Only creates a network of its own to open the web interface from your phone. Connect joins your home network, once you save it there. Sync Only sets the clock and turns Wi-Fi off."},
  {"Battery",      "Shows the battery as a percentage or as a voltage."},
  {"About",        "The version, a QR code with the user manual, the authors and system information."},
  {"Debug",        "Tests and internal values for developers. You do not need it to listen to the radio."},
};

const char *helpText(const char *label)
{
  for(size_t i=0 ; i<ITEM_COUNT(help) ; i++)
    if(!strcmp(help[i].label, label)) return(help[i].text);
  return("There is no help for this option yet. See the user manual in Settings, About.");
}

// Draw a text broken into rows that fit the screen
static void drawWrapped(const char *text)
{
  char row[64] = "";
  int y = HELP_TOP;

  for(int rows=0 ; rows<HELP_ROWS && *text ; rows++, y+=HELP_ROW)
  {
    row[0] = '\0';
    while(*text)
    {
      int word = strcspn(text, " ");
      char candidate[sizeof(row)];
      int len = snprintf(candidate, sizeof(candidate), "%s%s%.*s", row, *row? " " : "", word, text);
      if(*row && (len >= (int)sizeof(candidate) || spr.textWidth(candidate, FONT_SMALL) > HELP_WIDTH)) break;
      strlcpy(row, candidate, sizeof(row));
      text += word;
      while(*text==' ') text++;
    }
    spr.drawString(row, HELP_LEFT, y, FONT_SMALL);
  }
}

void helpDraw(const char *label, int index, int count)
{
  char text[16];

  spr.fillSprite(TH.bg);
  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text);
  spr.drawString(label, HELP_LEFT, 2, FONT_LARGE);

  snprintf(text, sizeof(text), "%d/%d", index + 1, count);
  spr.setTextDatum(TR_DATUM);
  spr.setTextColor(TH.text_muted);
  spr.drawString(text, HELP_LEFT + HELP_WIDTH, 6, FONT_SMALL);
  spr.drawFastHLine(0, 29, 320, TH.menu_border);

  spr.setTextDatum(TL_DATUM);
  spr.setTextColor(TH.text);
  drawWrapped(helpText(label));

  spr.setTextColor(TH.text_muted);
  spr.drawString("Rotate: next option", HELP_LEFT, 152, FONT_SMALL);
  spr.setTextDatum(TR_DATUM);
  spr.drawString("Click: back", HELP_LEFT + HELP_WIDTH, 152, FONT_SMALL);
  spr.setTextDatum(TL_DATUM);
  spr.pushSprite(0, 0);
}
