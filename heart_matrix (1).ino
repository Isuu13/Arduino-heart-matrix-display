/*
 * ============================================================
 *  HEART PATTERN — 1088BS 8x8 LED Dot Matrix
 *  Arduino UNO, direct drive (no MAX7219)
 * ============================================================
 *
 *  WIRING SUMMARY
 *  ──────────────
 *  ROWS  (cathodes, −)  → Arduino digital pins via direct wire
 *  COLs  (anodes,   +)  → Arduino pins via 220Ω resistor each
 *
 *  Row pins  D2–D9   → 1088BS row  pins (R1–R8)
 *  Col pins  D10–D13 → 1088BS cols C1–C4   (via 220Ω)
 *  Col pins  A0–A3   → 1088BS cols C5–C8   (via 220Ω)
 *
 *  LED lights when: ROW pin = LOW,  COL pin = HIGH
 *
 *  HEART PATTERN (1 = LED on)
 *  ──────────────────────────
 *       C1 C2 C3 C4 C5 C6 C7 C8
 *  R1:   0  1  1  0  0  1  1  0
 *  R2:   1  1  1  1  1  1  1  1
 *  R3:   1  1  1  1  1  1  1  1
 *  R4:   1  1  1  1  1  1  1  1
 *  R5:   0  1  1  1  1  1  1  0
 *  R6:   0  0  1  1  1  1  0  0
 *  R7:   0  0  0  1  1  0  0  0
 *  R8:   0  0  0  0  0  0  0  0
 * ============================================================
 */

// ── Pin assignments ──────────────────────────────────────────

// Row pins (cathodes). ROW is active-LOW: set LOW to enable.
const int ROW_PINS[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };

// Column pins (anodes). COL is active-HIGH: set HIGH to light LED.
// D10–D13 = cols 1–4,  A0(14)–A3(17) = cols 5–8
const int COL_PINS[8] = { 10, 11, 12, 13, A0, A1, A2, A3 };

// ── Heart bitmap ─────────────────────────────────────────────
// Each byte = one row, bit 7 = col 1 (leftmost), bit 0 = col 8
const byte HEART[8] = {
  0b01100110,   // Row 1
  0b11111111,   // Row 2
  0b11111111,   // Row 3
  0b11111111,   // Row 4
  0b01111110,   // Row 5
  0b00111100,   // Row 6
  0b00011000,   // Row 7
  0b00000000    // Row 8
};

// ── How long each row stays lit per scan cycle (microseconds)
// 2000 µs × 8 rows = ~16 ms full refresh → ~60 Hz, flicker-free
const unsigned int ROW_DELAY_US = 2000;

// ─────────────────────────────────────────────────────────────
void setup() {
  // Configure all row and column pins as outputs
  for (int i = 0; i < 8; i++) {
    pinMode(ROW_PINS[i], OUTPUT);
    pinMode(COL_PINS[i], OUTPUT);
  }
  // Start with everything off
  allOff();
}

// ─────────────────────────────────────────────────────────────
void loop() {
  displayBitmap(HEART);
}

// ─────────────────────────────────────────────────────────────
// Scan through all 8 rows and light the correct columns
void displayBitmap(const byte bitmap[8]) {
  for (int row = 0; row < 8; row++) {

    // 1. Set the active row LOW (enables that row's cathode)
    digitalWrite(ROW_PINS[row], LOW);

    // 2. Set each column based on the bitmap bit
    for (int col = 0; col < 8; col++) {
      // bit 7 is col 0 (leftmost), shift accordingly
      bool ledOn = (bitmap[row] >> (7 - col)) & 1;
      digitalWrite(COL_PINS[col], ledOn ? HIGH : LOW);
    }

    // 3. Hold for the row period
    delayMicroseconds(ROW_DELAY_US);

    // 4. Turn everything off before moving to the next row
    //    (prevents ghosting between rows)
    allOff();
  }
}

// ─────────────────────────────────────────────────────────────
// Turn off all rows and columns
void allOff() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(ROW_PINS[i], HIGH);   // rows idle HIGH (disabled)
    digitalWrite(COL_PINS[i], LOW);    // cols idle LOW  (disabled)
  }
}

/*
 * ============================================================
 *  TROUBLESHOOTING
 * ──────────────────
 *  ✗ Nothing lights up
 *    → Check 220Ω resistors on every column wire
 *    → Verify ROW and COL pin assignments match your matrix
 *    → Test a single LED: set one ROW LOW, one COL HIGH
 *
 *  ✗ Heart is mirrored horizontally
 *    → Your matrix column order is reversed — flip COL_PINS[]
 *       or reverse the bit order in the bitmap bytes
 *
 *  ✗ Heart is upside-down
 *    → Your row order is reversed — reverse ROW_PINS[]
 *
 *  ✗ Flickering / ghosting
 *    → Increase ROW_DELAY_US (try 3000)
 *    → Make sure allOff() runs between every row
 *
 *  ✗ Wrong LEDs light (shifted pattern)
 *    → 1088BS pin numbering varies by maker; verify with a
 *       multimeter: probe row & col pins until one LED lights,
 *       then update ROW_PINS[] / COL_PINS[] accordingly
 * ============================================================
 */
