# Build progress and memory usage for GNU Make and the ARM GNU toolchain.
# Keep this file beside the project's Makefile. Use make V=1 for full commands.

ifneq ($(V),1)
stm32_quiet := @
ifeq ($(findstring s,$(firstword -$(MAKEFLAGS))),)
define stm32_step
@color= reset=; \
	if [ -t 1 ] && [ "$${TERM:-dumb}" != dumb ] && [ -z "$${NO_COLOR:-}" ]; then \
		color='\033[$(3)m'; reset='\033[0m'; \
	fi; \
	printf '  $(if $(4),%-8s ,%s)%b%-4s%b %s\n' '$(4)' "$$color" '$(1)' "$$reset" '$(2)'
endef

ifeq ($(STM32_COMPILE_PLAN),1)
stm32_compile_step = @echo STM32_COMPILE_STEP
else ifeq ($(findstring n,$(firstword -$(MAKEFLAGS))),)
# Count only the object recipes selected for this invocation, including incremental builds.
define stm32_compile_step
$(if $(stm32_compile_total),,$(eval stm32_compile_total := $(or $(shell \
	plan=$$($(MAKE) -n -j1 --no-print-directory STM32_COMPILE_PLAN=1 -- \
		$(foreach goal,$(MAKECMDGOALS),'$(subst ','"'"',$(goal))') 2>/dev/null) && \
	printf '%s\n' "$$plan" | awk '/^echo STM32_COMPILE_STEP$$/ { count++ } END { print count + 0 }'),0)))
$(eval stm32_compile_steps += x)
$(call stm32_step,$(1),$(notdir $<),36,[$(words $(stm32_compile_steps))$(if $(filter-out 0,$(stm32_compile_total)),/$(stm32_compile_total))])
endef
endif
endif
endif

stm32_link_command = $(CC) $(1) $(LDFLAGS) -Wl,--print-memory-usage -o "$@"

ifeq ($(V),1)
stm32_link = $(call stm32_link_command,$(1))
else
define stm32_link
@link_status=0; \
	link_output=$$(LC_ALL=C $(call stm32_link_command,$(1))) || link_status=$$?; \
	filled='='; empty='-'; \
	case "$${LC_ALL:-$${LC_CTYPE:-$${LANG:-}}}" in \
		*UTF-8*|*utf8*|*UTF8*) \
			if [ -t 1 ] && [ "$${TERM:-dumb}" != dumb ]; then filled='━'; empty='─'; fi ;; \
	esac; \
	printf '%s' "$$link_output" | LC_ALL=C awk -v filled="$$filled" -v empty="$$empty" '\
		function meter(percent, segments, i, bar) { \
			segments = int((percent + 0) * 12 / 100 + 0.5); \
			for (i = 1; i <= 12; i++) \
				bar = bar (i <= segments ? filled : empty); \
			return bar; \
		} \
		/^Memory region[[:space:]]/ { report = 1; next } \
		report && /^[[:space:]]*(RAM|FLASH|CCMRAM):[[:space:]]/ && NF == 6 { \
			region = $$1 == "FLASH:" ? "Flash" : ($$1 == "CCMRAM:" ? "CCMRAM" : "RAM"); \
			rows[$$1] = sprintf("  %-6s  %s   %7s   %8s / %s %s", \
				region, meter($$6), $$6, $$2 " " $$3, $$4, $$5); \
			next; \
		} \
		{ print } \
		END { \
			if ("FLASH:" in rows || "RAM:" in rows || "CCMRAM:" in rows) { \
				print ""; \
				if ("FLASH:" in rows) print rows["FLASH:"]; \
				if ("RAM:" in rows) print rows["RAM:"]; \
				if ("CCMRAM:" in rows) print rows["CCMRAM:"]; \
				print ""; \
			} \
		}' && exit "$$link_status"
endef
endif

# Retain projects' size checks and allow detailed section output in verbose mode.
ifneq ($(strip $(FLASH_SIZE) $(RAM_SIZE)),)
define stm32_check_size
@sections=$$(LC_ALL=C $(SIZE) "$@") && \
	$(if $(filter 1,$(V)),printf '%s\n' "$$sections" &&) \
	printf '%s\n' "$$sections" | LC_ALL=C awk -v flash_limit='$(FLASH_SIZE)' -v ram_limit='$(RAM_SIZE)' '\
		NR == 2 && NF >= 5 { \
			seen = 1; \
			if (flash_limit != "" && $$1 + $$2 > flash_limit) { print "ERROR: Flash overflow!"; exit 1 } \
			if (ram_limit != "" && $$2 + $$3 > ram_limit) { print "ERROR: RAM overflow!"; exit 1 } \
		} \
		END { if (!seen) exit 1 }'
endef
else ifeq ($(V),1)
stm32_check_size = $(SIZE) "$@"
endif
