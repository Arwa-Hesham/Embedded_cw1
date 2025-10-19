*** Settings ***
Documentation    Embedded Systems Project Test Cases for UART-based LED and Button Control
...              The system controls an LED through UART commands ("led_on", "led_off") 
...              and reports button status ("Button Pressed", "Button Released") via UART.

*** Test Cases ***

Test Case 1: Verify System Initialization
    [Documentation]    Ensure the system initializes correctly and sends the startup message via UART.
    # Arrange (Set up the test environment)
    Connect the microcontroller board via serial (baud rate 9600).
    Open the serial monitor.

    # Act (Perform the action to be tested)
    Power on or reset the microcontroller.

    # Assert (Verify the expected outcome)
    Verify that UART outputs: "System Initialized"
    Verify that UART outputs: "Send 'led_on' to turn LED ON, 'led_off' to turn LED OFF"
    Ensure LED is initially OFF.

---

Test Case 2: LED ON Command via UART
    [Documentation]    Verify that sending "led_on" through UART turns the LED ON and confirms state.
    # Arrange (Set up the test environment)
    Ensure the microcontroller is powered and the LED is initially OFF.
    Open serial connection.

    # Act (Perform the action to be tested)
    Send the UART command "led_on".

    # Assert (Verify the expected outcome)
    Verify that the LED physically turns ON.
    Verify UART output: "Received: led_on"
    Verify UART output: "LED is ON".

---

Test Case 3: LED OFF Command via UART
    [Documentation]    Verify that sending "led_off" through UART turns the LED OFF and confirms state.
    # Arrange (Set up the test environment)
    Ensure the LED is currently ON.
    Serial communication is active.

    # Act (Perform the action to be tested)
    Send the UART command "led_off".

    # Assert (Verify the expected outcome)
    Verify that the LED physically turns OFF.
    Verify UART output: "Received: led_off"
    Verify UART output: "LED is OFF".

---

Test Case 4: Invalid UART Command Handling
    [Documentation]    Verify system behavior when an invalid UART command is received.
    # Arrange (Set up the test environment)
    Ensure serial communication is active.

    # Act (Perform the action to be tested)
    Send an invalid command, e.g., "ledn_on" or "turn_on".

    # Assert (Verify the expected outcome)
    Verify UART output: "Received: ledn_on"
    Verify UART output: "Unknown command."
    Verify that LED state does not change.

---

Test Case 5: Button Press Detection
    [Documentation]    Verify that pressing the button is correctly detected and reported via UART.
    # Arrange (Set up the test environment)
    Ensure the system is initialized and UART is active.

    # Act (Perform the action to be tested)
    Physically press the button connected to the input pin.

    # Assert (Verify the expected outcome)
    Verify UART output: "Button Pressed"
    Ensure the output only appears once per press (debounced if applicable).

---

Test Case 6: Button Release Detection
    [Documentation]    Verify that releasing the button is correctly detected and reported via UART.
    # Arrange (Set up the test environment)
    Button is currently pressed, and UART is active.

    # Act (Perform the action to be tested)
    Release the button.

    # Assert (Verify the expected outcome)
    Verify UART output: "Button Released"
    Ensure the output only appears once per release.

---

Test Case 7: Concurrent UART and Button Interaction
    [Documentation]    Verify the system can handle UART commands and button inputs simultaneously without conflicts.
    # Arrange (Set up the test environment)
    Ensure the microcontroller is initialized.
    LED is initially OFF, button connected.

    # Act (Perform the action to be tested)
    While pressing and releasing the button, send "led_on" and "led_off" commands alternately.

    # Assert (Verify the expected outcome)
    Verify all UART messages are printed correctly without data corruption.
    Verify LED responds correctly to UART commands.
    Verify button state messages are not delayed or missed.

---

Test Case 8: UART Noise or Partial Command
    [Documentation]    Verify system behavior when partial or corrupted UART data is received.
    # Arrange (Set up the test environment)
    Open serial connection.

    # Act (Perform the action to be tested)
    Send partial command "le", or noise characters like "@#$%".

    # Assert (Verify the expected outcome)
    Verify UART output: "Received: le"
    Verify UART output: "Unknown command."
    Ensure LED state remains unchanged.

---

Test Case 9: Power Cycle Behavior
    [Documentation]    Ensure LED and button states reset properly after a power cycle.
    # Arrange (Set up the test environment)
    Turn LED ON using UART ("led_on").

    # Act (Perform the action to be tested)
    Power off the system, then power it back on.

    # Assert (Verify the expected outcome)
    Verify UART outputs initialization message again.
    Verify LED returns to default OFF state.
    Verify system still responds correctly to UART and button inputs.

---

Test Case 10: UART Communication Stability
    [Documentation]    Validate UART stability during prolonged communication.
    # Arrange (Set up the test environment)
    Ensure the microcontroller and serial terminal are connected.

    # Act (Perform the action to be tested)
    Continuously send alternating "led_on" and "led_off" commands every second for 5 minutes.

    # Assert (Verify the expected outcome)
    Verify no loss of communication or corrupted UART data.
    Verify LED toggles correctly and UART always prints expected messages.
