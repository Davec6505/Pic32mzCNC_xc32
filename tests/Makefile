RD := \033[31m
GR := \033[32m
YL := \033[33m
BL := \033[34m
CY := \033[36m
NC := \033[0m

SHELL := sh.exe
HOST_CC := gcc
HOST_FLAGS := -std=c99 -Wall -Wextra -Werror

define run_test
@if $(1) && MSYS_NO_PATHCONV=1 cmd.exe /c "$(2)"; then \
	printf '$(GR)PASS: %s$(NC)\n' "$(3)"; \
else \
	printf '$(RD)FAIL: %s$(NC)\n' "$(3)" >&2; \
	exit 1; \
fi
endef

.PHONY: test planner protocol motion_handoff real_planner_handoff settings uart4_receive uart_utils utils kinematics stepper direct_motion limits tmr23 motion_sim

test: planner protocol motion_handoff real_planner_handoff settings uart4_receive uart_utils utils kinematics stepper direct_motion limits tmr23 motion_sim

planner:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "planner_test.c" "..\srcs\motion\planner.c" "..\srcs\motion\planner_geometry.c" -o "..\datasheets\.copilot\planner_host_test.exe",..\datasheets\.copilot\planner_host_test.exe,planner)

protocol:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\gcode" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "gcode_protocol_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\runtime.c" "..\srcs\gcode\gcode_parser.c" "..\srcs\motion\settings.c" "..\srcs\peripheral\uart_utils.c" "..\srcs\motion\planner_geometry.c" -o "..\datasheets\.copilot\protocol_host_test.exe",..\datasheets\.copilot\protocol_host_test.exe,protocol)

motion_handoff:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -DGCODE_MOTION_HANDOFF_TEST -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\gcode" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "gcode_protocol_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\runtime.c" "..\srcs\gcode\gcode_parser.c" "..\srcs\motion\settings.c" "..\srcs\peripheral\uart_utils.c"  	"..\srcs\gcode\gcode_coordinator.c" "..\srcs\motion\planner_geometry.c" "..\srcs\motion\stepper.c" "..\srcs\motion\kinematics.c" "..\srcs\motion\arc.c" -lm -o "..\datasheets\.copilot\motion_handoff_host_test.exe",..\datasheets\.copilot\motion_handoff_host_test.exe,motion_handoff)

real_planner_handoff:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -DGCODE_MOTION_HANDOFF_TEST -DGCODE_REAL_PLANNER_TEST -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\gcode" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "gcode_protocol_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\runtime.c" "..\srcs\gcode\gcode_parser.c" "..\srcs\motion\planner.c" "..\srcs\motion\settings.c" "..\srcs\peripheral\uart_utils.c" 	"..\srcs\gcode\gcode_coordinator.c" "..\srcs\motion\planner_geometry.c" "..\srcs\motion\stepper.c" "..\srcs\motion\kinematics.c" "..\srcs\motion\arc.c" -lm -o "..\datasheets\.copilot\real_planner_handoff_test.exe",..\datasheets\.copilot\real_planner_handoff_test.exe,real_planner_handoff)

settings:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "settings_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\motion\settings.c" -o "..\datasheets\.copilot\settings_host_test.exe",..\datasheets\.copilot\settings_host_test.exe,settings)

uart4_receive:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs\peripheral" -I"..\incs" 	-I"..\incs\peripheral\tmrs" 	"uart4_receive_test.c" "..\srcs\runtime.c"  -o "..\datasheets\.copilot\uart4_receive_host_test.exe",..\datasheets\.copilot\uart4_receive_host_test.exe,uart4_receive)

uart_utils:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" -I"..\incs" "uart_utils_test.c" "..\srcs\peripheral\uart_utils.c" -o "..\datasheets\.copilot\uart_utils_host_test.exe",..\datasheets\.copilot\uart_utils_host_test.exe,uart_utils)

utils:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\incs\gcode" "utils_test.c" "..\srcs\gcode\utils.c" -o "..\datasheets\.copilot\utils_host_test.exe",..\datasheets\.copilot\utils_host_test.exe,utils)

kinematics:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs\motion" -I"..\incs"  "kinematics_test.c" "..\srcs\motion\kinematics.c" -o "..\datasheets\.copilot\kinematics_host_test.exe",..\datasheets\.copilot\kinematics_host_test.exe,kinematics)

stepper:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" 	"..\srcs\runtime.c" "stepper_test.c" "..\srcs\motion\stepper.c" "..\srcs\motion\kinematics.c" -lm -o "..\datasheets\.copilot\stepper_host_test.exe",..\datasheets\.copilot\stepper_host_test.exe,stepper)

direct_motion:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\gcode" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "direct_motion_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\runtime.c" "..\srcs\gcode\gcode_parser.c" "..\srcs\gcode\gcode_coordinator.c" "..\srcs\motion\planner.c" "..\srcs\motion\planner_geometry.c" "..\srcs\motion\stepper.c" "..\srcs\motion\kinematics.c" "..\srcs\motion\arc.c" "..\srcs\motion\settings.c" "..\srcs\peripheral\uart_utils.c" -lm -o "..\datasheets\.copilot\direct_motion_host_test.exe",..\datasheets\.copilot\direct_motion_host_test.exe,direct_motion)

tmr23:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs\peripheral\tmrs" -I"..\incs" "tmr23_test.c" -o "..\datasheets\.copilot\tmr23_host_test.exe",..\datasheets\.copilot\tmr23_host_test.exe,tmr23)

limits:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"..\incs" "limits_test.c" "..\srcs\runtime.c" -o "..\datasheets\.copilot\limits_host_test.exe",..\datasheets\.copilot\limits_host_test.exe,limits)
motion_sim:
	$(call run_test,$(HOST_CC) $(HOST_FLAGS) -I"..\tests\mocks" -I"." -I"..\incs" -I"..\incs\gcode" -I"..\incs\motion" -I"..\incs\peripheral" -I"..\incs\peripheral\tmrs" "motion_sim_test.c" "settings_nvm_mock.c" "mocks\tmr4_mock.c" "..\srcs\runtime.c" "..\srcs\gcode\gcode_parser.c" "..\srcs\gcode\gcode_coordinator.c" "..\srcs\motion\planner.c" "..\srcs\motion\planner_geometry.c" "..\srcs\motion\stepper.c" "..\srcs\motion\kinematics.c" "..\srcs\motion\arc.c" "..\srcs\motion\settings.c" "..\srcs\peripheral\uart_utils.c" -lm -o "..\datasheets\.copilot\motion_sim_test.exe",..\datasheets\.copilot\motion_sim_test.exe,motion_sim)
