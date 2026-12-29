doc for blink program

*) What a timer is:
-> A timer is a peripheral in a MCU, which consists of, at it's core, a register which increments(or decrements on the basis of the configuration of the peripheral), called the counter. Around this register, more features are present like a comparator which compares the value of the counter. 

-> A register which stores a certain input and when the counter and this register matches, some action is performed. This is called output compare. 

-> Input capture is used by using a pin as input and using the signals received from the pin and perform actions, like measure the duty cycle of the signal, which is a common application for measure the duty cycle of an input PWM signal. 

These registers are often called channels and on 8-bit systems there are only output compare registers, and sometimes input capture functionalities. 

-> A prescaler value is a value which divides the clock source to the timer by it's value and uses that signal for operation of the timer. For example, if the clock source to the timer is 8mhz, and the prescaler is configured to 8000, the timer's input frequency would become 1Khz. Which means the counter will tick 1000 times in one second.  

-> The timer is often the collection of these registers: the counter, prescaler which divides the clock input for the counter by a configurable value. 
 

*) How timer works on the STM32 blue pill: 
-> Blue pill has 4 general purpose timers, namely, TIM2-TIM5. All of them have the following features:
1) The 16 bit counter 
2) 16-bit prescaler 
3) 16-bit auto-reload register 
4) 4 configurable channels which can generate waveforms, input capture, output compare or for one-pulse output mode

-> The prescaler is buffered, and so is the auto-reload register(if you enable it). "Buffered" means that any changes to the particular register is first stored in a temporary register and then, when an UPDATE event is generated, it is transferred into the actual register. 

-> ARR (Auto-reload Register) is a register in the general purpose timer of the STM32 which sets the TOP value for a timer, that is, when the counter hits the ARR's value, the counter rolls back to 0(or UP, based on the configuration of the timer, if it counts up or down)

-> 

*) Order of things:
1) Enable clock to the tim2 and the portb peripherals from RCC.

2) Initialize the tim2 peripheral with the following configuration:
a) Enable buffered ARR (auto reload register)
b) set the prescaler to 7999 (the desired value is 8000)
c) Set the ARR value to 1000 (the desired value is 1000 ticks, and since the overflow and rollback itself takes one tick, so the total tick per one UIF bit is 1s)

3) The tim_init function also force generates an update event for loading the values from the buffer into the actual register, clears the UIF and then enables the counter. 

4) The steps 2 and 3 are made into a function tim_init, which is called by the setup function

5) The setup function sets the PB0 pin to output 10mhz and calls the tim_init function too. 

6) There is a delay1s function which, when called, clears the UIF, and polls the UIF. Since we used 7999 as the prescaler and the ARR value is 999, the delay generated will be for 1s. 

7) The UIF bit is clear at the start of the function, not after, contrary to general flows. 

*) Explanation of code: 

-> The code uses address macros, and the address macros themselves are hardcoded for the registers which are used. 

-> The entire program is divded into 3 functions, main function calls setup which setups the LED to output 10mhz and also calls the tim_init function

-> The time init configures the tim2 peripherals, generates an update event, and clears UIF, and enables the counter in the last


*) bug log:
1) I configured the tim6 and wrote code using timer 6 for measuring time, but I didn't notice that the Reference manual isn't fully applicable to every device, and since I am using a medium density device, tim6 doesn't exist for my device, only 1 advanced and 4 basic timers exist, timers 2-5.

2) I wrote 1 to UIF bit, to clear it, and it was muscle memory from my work on atmega328P, but this device requires me to write a '0' to clear the flag.
