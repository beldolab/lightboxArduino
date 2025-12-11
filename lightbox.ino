#include <FastLED.h>

// --- Configuration ---

// Define the number of LEDs and the pin they are connected to
#define NUM_LEDS 12        // Total number of LEDs in your strip
#define LED_PIN 4          // Digital pin the Data line (DIN) is connected to
#define COLOR_ORDER GRB    // Or RGB, depends on your LED strip (common for NeoPixels)
#define CHIPSET WS2812B    // Or APA102, etc., based on your strip type

// Define two distinct global brightness levels
#define BRIGHTNESS_HIGH 255 // Maximum brightness (0-255)
#define BRIGHTNESS_LOW 50   // Low brightness (0-255)

// The delay between frames/updates (in milliseconds)
#define FRAME_DELAY 20

// Define the LED array object
CRGB leds[NUM_LEDS];

// Define a variable to track the current state (pattern/brightness)
int currentState = 0; // Start with state 0 (default, shows black)

// --- Setup Function ---
void setup() {
  // Initialize the FastLED library
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS)
    .setCorrection(TypicalLEDStrip);

  // Set initial global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // Optional: Start serial for debugging
  Serial.begin(115200);
  Serial.println("FastLED Brightness Switcher Initialized.");
}

// --- Helper Functions for Patterns ---

// Pattern 1: A smooth, slow color change (High Brightness)
void pattern_color_wipe_high() {
  // Set the global brightness
  FastLED.setBrightness(BRIGHTNESS_HIGH);

  // The hue is based on a slow counter
  static uint8_t gHue = 0;
  gHue++;

  // Fill the entire strip with a solid, changing color
  fill_solid(leds, NUM_LEDS, CHSV(gHue, 255, 255)); // Full Saturation, Full Value (Brightness is controlled by setBrightness)

  // Send the data to the LEDs
  FastLED.show();
  delay(FRAME_DELAY);
}

// Pattern 2: Alternating dots (Low Brightness)
void pattern_dots_low() {
  // Set the global brightness
  FastLED.setBrightness(BRIGHTNESS_LOW);

  // Clear the array (turn all LEDs off)
  fill_solid(leds, NUM_LEDS, CRGB::Black);

  // Turn on two specific LEDs
  // The dot position moves slowly down the strip
  int dotPosition = beatsin8(10, 0, NUM_LEDS - 1); // 10 BPM, range 0 to NUM_LEDS-1

  // Set the primary dot to a bright color (Red/Orange)
  leds[dotPosition] = CHSV(HUE_RED + 30, 255, 255);

  // Set a second, mirrored dot
  int secondDot = (NUM_LEDS - 1) - dotPosition;
  leds[secondDot] = CHSV(HUE_BLUE, 255, 255);

  // Send the data to the LEDs
  FastLED.show();
  delay(FRAME_DELAY);
}


// --- Main Loop ---
void loop() {
  // Check for input (Simulated Digital Input Change)
  if (digitalRead(4) == HIGH) { currentState = 1; } 
  else if (digitalRead(5) == HIGH) { currentState = 2; }
  else { currentState = 0;}
  // --- Simulating a change every 5 seconds for demonstration ---
  /*static unsigned long lastChangeTime = 0;
  if (millis() - lastChangeTime > 5000) { // Switch state every 5 seconds
    currentState = (currentState == 1) ? 2 : 1; // Toggle between 1 and 2
    Serial.print("Switching to State: ");
    Serial.println(currentState);
    lastChangeTime = millis();
  }*/
  // --- End of Simulation ---

  // State Machine to run the appropriate pattern
  switch (currentState) {
    case 1:
      pattern_color_wipe_high();
      break;

    case 2:
      pattern_dots_low();
      break;

    default:
      // Fallback: clear the strip if the state is invalid
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
      break;
  }
}