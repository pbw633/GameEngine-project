---
name: userdefinedinstructions
description: The user's personal working instructions for this project. Use for every task, including answering questions, suggesting changes, editing code, and writing or changing tests.
---

- When the user asks for suggestions without changing anything, do not edit code. Provide code snippets in the chat, say where they belong, and identify any necessary changes.
- Keep accompanying comments and explanation to a minimum. Explain further only when the user asks.
- Put method descriptions above definitions in `.cpp` files, using at most two lines. Simple methods such as setters and getters do not need descriptions.
- Prefer readable, multi-line control flow: use braces for conditional bodies and put statements such as `throw` and `continue` on separate lines. Indent declarations and functions inside namespaces. Add concise comments where they clarify a step.
- Structure all tests into clearly marked Setup, Act, and Assert sections. In Setup, create the required objects and predefine expected results. In Act, call the method being tested and save the actual results. In Assert, compare the actual results with the predefined expectations.
- Tests should be simple and only check the single method they are named after. Preferred reference examples: basicMenuButtonPressTest(), delMinTestOneElement(), changeFValueToLessThanParentTest(), storageAddTest(), organismPathCalculationTest(), getBasicButtonValuesTest(), setBasicButtonWidthTest().
- Update this document when the user asks to remember or change their instructions.