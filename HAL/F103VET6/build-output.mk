# Build progress and memory usage for GNU Make and the ARM GNU toolchain.
# Keep this file beside the project's Makefile. Use make V=1 for full commands.
# Uses pure POSIX sh (no awk) when a POSIX shell is active, and cmd.exe plus
# built-in Windows PowerShell 5.1 when running native Windows GNU Make without MSYS2.

ifndef STM32_IS_POSIX_SH
ifeq ($(OS),Windows_NT)
STM32_IS_POSIX_SH := $(if $(filter 2,$(shell echo $$((1+1)))),1,)
else
STM32_IS_POSIX_SH := 1
endif
endif

# GNU Make 4.0+ provides $(file ...) for linker response files on Windows.
STM32_HAS_FILE := $(if $(filter 4.% 5.% 6.%,$(MAKE_VERSION)),1,)
STM32_IS_DRY_RUN := $(if $(findstring n,$(firstword -$(MAKEFLAGS))),1,)

ifeq ($(STM32_IS_POSIX_SH),1)
stm32_mkdir = @mkdir -p "$(1)"
else
stm32_mkdir = @(if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))" 2>nul) & (if exist "$(subst /,\,$(1))" (exit /b 0) else (mkdir "$(subst /,\,$(1))" 2>nul & if exist "$(subst /,\,$(1))" (exit /b 0) else (exit /b 1)))
endif

ifneq ($(V),1)
stm32_quiet := @
ifeq ($(findstring s,$(firstword -$(MAKEFLAGS))),)
ifeq ($(STM32_IS_POSIX_SH),1)
define stm32_step
@color= reset=; \
	if [ -t 1 ] && [ "$${TERM:-dumb}" != dumb ] && [ -z "$${NO_COLOR:-}" ]; then \
		color='\033[$(3)m'; reset='\033[0m'; \
	fi; \
	printf '  $(if $(4),%-8s ,%s)%b%-4s%b %s\n' '$(4)' "$$color" '$(1)' "$$reset" '$(2)'
endef
else
define stm32_step
@echo   $(if $(4),$(4) ,)$(1) $(2)
endef
endif

ifeq ($(STM32_COMPILE_PLAN),1)
stm32_compile_step = @echo STM32_COMPILE_STEP
else ifneq ($(STM32_IS_DRY_RUN),1)
# Count only the object recipes selected for this invocation, including incremental builds.
define stm32_compile_step
$(if $(stm32_compile_total),,$(eval stm32_compile_total := $(words $(filter STM32_COMPILE_STEP,$(shell $(MAKE) -n -j1 --no-print-directory STM32_COMPILE_PLAN=1 -- $(if $(STM32_IS_POSIX_SH),$(foreach goal,$(MAKECMDGOALS),'$(subst ','"'"',$(goal))') 2>/dev/null,$(foreach goal,$(MAKECMDGOALS),"$(goal)") 2>nul))))))
$(eval stm32_compile_steps += x)
$(call stm32_step,$(1),$(notdir $<),36,[$(words $(stm32_compile_steps))$(if $(filter-out 0,$(stm32_compile_total)),/$(stm32_compile_total))])
endef
endif
endif
endif

stm32_link_command = $(CC) $(1) $(LDFLAGS) -Wl,--print-memory-usage -o "$@"

ifeq ($(V),1)
ifeq ($(STM32_IS_POSIX_SH),1)
stm32_link = $(call stm32_link_command,$(1))
else
define stm32_link
$(if $(and $(STM32_HAS_FILE),$(if $(STM32_IS_DRY_RUN),,1)),$(file >$(BUILD_DIR)/link.rsp,$(1)))
$(call stm32_link_command,$(if $(STM32_HAS_FILE),@$(BUILD_DIR)/link.rsp,$(1)))
endef
endif
else ifeq ($(STM32_IS_POSIX_SH),1)
define stm32_link
@link_status=0; \
	link_output=$$(LC_ALL=C $(call stm32_link_command,$(1))) || link_status=$$?; \
	filled='='; empty='-'; \
	case "$${LC_ALL:-$${LC_CTYPE:-$${LANG:-}}}" in \
		*UTF-8*|*utf8*|*UTF8*) \
			if [ -t 1 ] && [ "$${TERM:-dumb}" != dumb ]; then filled='━'; empty='─'; fi ;; \
	esac; \
	cr=$$(printf '\r'); \
	stm32_meter() { \
		pct=$${1%\%}; \
		case "$$pct" in \
			*.*) whole=$${pct%%.*}; frac=$${pct#*.} ;; \
			*) whole=$$pct; frac=00 ;; \
		esac; \
		frac="$${frac}00"; frac="$${frac%"$${frac#??}"}"; frac="$${frac#0}"; \
		hundredths=$$(( $${whole:-0} * 100 + $${frac:-0} )); \
		segs=$$(( (hundredths * 12 + 5000) / 10000 )); \
		bar=''; i=1; \
		while [ "$$i" -le 12 ]; do \
			if [ "$$i" -le "$$segs" ]; then bar="$$bar$$filled"; else bar="$$bar$$empty"; fi; \
			i=$$((i + 1)); \
		done; \
		printf '%s' "$$bar"; \
	}; \
	if [ -n "$$link_output" ]; then \
		printf '%s\n' "$$link_output" | { \
			report=0; row_flash=''; row_ram=''; row_ccmram=''; \
			while IFS= read -r line; do \
				line=$${line%$$cr}; \
				case "$$line" in \
					"Memory region"* ) report=1; continue ;; \
				esac; \
				if [ "$$report" -eq 1 ]; then \
					set -- $$line; \
					if [ "$$#" -eq 6 ]; then \
						case "$$1" in \
							FLASH:) row_flash=$$(printf '  %-6s  %s   %7s   %8s / %s %s' 'Flash' "$$(stm32_meter "$$6")" "$$6" "$$2 $$3" "$$4" "$$5"); continue ;; \
							RAM:) row_ram=$$(printf '  %-6s  %s   %7s   %8s / %s %s' 'RAM' "$$(stm32_meter "$$6")" "$$6" "$$2 $$3" "$$4" "$$5"); continue ;; \
							CCMRAM:) row_ccmram=$$(printf '  %-6s  %s   %7s   %8s / %s %s' 'CCMRAM' "$$(stm32_meter "$$6")" "$$6" "$$2 $$3" "$$4" "$$5"); continue ;; \
						esac; \
					fi; \
				fi; \
				printf '%s\n' "$$line"; \
			done; \
			if [ -n "$$row_flash" ] || [ -n "$$row_ram" ] || [ -n "$$row_ccmram" ]; then \
				printf '\n'; \
				[ -n "$$row_flash" ] && printf '%s\n' "$$row_flash"; \
				[ -n "$$row_ram" ] && printf '%s\n' "$$row_ram"; \
				[ -n "$$row_ccmram" ] && printf '%s\n' "$$row_ccmram"; \
				printf '\n'; \
			fi; \
		}; \
	fi; \
	exit "$$link_status"
endef
else
define stm32_link
$(if $(and $(STM32_HAS_FILE),$(if $(STM32_IS_DRY_RUN),,1)),$(file >$(BUILD_DIR)/link.rsp,$(1)))
@$(call stm32_link_command,$(if $(STM32_HAS_FILE),@$(BUILD_DIR)/link.rsp,$(1))) > "$(subst /,\,$(BUILD_DIR)/.link-usage.txt)"
@powershell.exe -NoProfile -Command "$$p='$(BUILD_DIR)/.link-usage.txt'; $$lines=Get-Content -LiteralPath $$p; Remove-Item -LiteralPath $$p -Force -ErrorAction SilentlyContinue; $$rep=$$false; $$rows=@{}; foreach ($$l in $$lines) { if ($$l -match '^Memory region\s') { $$rep=$$true; continue }; if ($$rep -and $$l -match '^\s*(FLASH|RAM|CCMRAM):\s+(\S+\s+\S+)\s+(\S+\s+\S+)\s+([0-9.]+)%') { $$k=$$Matches[1]; $$lbl=if($$k -eq 'FLASH'){'Flash'}else{$$k}; $$pct=[double]::Parse($$Matches[4],[Globalization.CultureInfo]::InvariantCulture); $$n=[int][math]::Floor($$pct*12/100+0.5); if($$n -lt 0){$$n=0}; if($$n -gt 12){$$n=12}; $$bar=('='*$$n)+('-'*(12-$$n)); $$rows[$$k]=('  {0,-6}  {1}   {2,7}   {3,8} / {4}' -f $$lbl,$$bar,($$Matches[4]+'%'),$$Matches[2],$$Matches[3]); continue }; Write-Output $$l }; if ($$rows.Count -gt 0) { Write-Output ''; foreach ($$k in @('FLASH','RAM','CCMRAM')) { if ($$rows.ContainsKey($$k)) { Write-Output $$rows[$$k] } }; Write-Output '' }"
endef
endif

# Retain projects' size checks and allow detailed section output in verbose mode.
ifneq ($(strip $(FLASH_SIZE) $(RAM_SIZE)),)
ifeq ($(STM32_IS_POSIX_SH),1)
define stm32_check_size
@sections=$$(LC_ALL=C $(SIZE) "$@") && \
	$(if $(filter 1,$(V)),printf '%s\n' "$$sections" &&) \
	cr=$$(printf '\r') && \
	printf '%s\n' "$$sections" | { \
		seen=0; line_no=0; \
		while IFS= read -r line; do \
			line=$${line%$$cr}; \
			line_no=$$((line_no + 1)); \
			if [ "$$line_no" -eq 2 ]; then \
				set -- $$line; \
				if [ "$$#" -ge 5 ]; then \
					seen=1; \
					$(if $(strip $(FLASH_SIZE)),if [ "$$(($$1 + $$2))" -gt "$(FLASH_SIZE)" ]; then printf 'ERROR: Flash overflow!\n'; exit 1; fi;) \
					$(if $(strip $(RAM_SIZE)),if [ "$$(($$2 + $$3))" -gt "$(RAM_SIZE)" ]; then printf 'ERROR: RAM overflow!\n'; exit 1; fi;) \
				fi; \
				break; \
			fi; \
		done; \
		[ "$$seen" -eq 1 ]; \
	}
endef
else
define stm32_check_size
@powershell.exe -NoProfile -Command "$$s=& '$(SIZE)' '$@'; if ($$LASTEXITCODE -ne 0) { exit $$LASTEXITCODE }; $(if $(filter 1,$(V)),$$s | Write-Output;) $$lines=@($$s); if ($$lines.Count -lt 2) { exit 1 }; $$r=$$lines[1].Trim() -split '\s+'; if ($$r.Count -lt 5) { exit 1 }; $$t=[int64]$$r[0]; $$d=[int64]$$r[1]; $$b=[int64]$$r[2]; $(if $(strip $(FLASH_SIZE)),if ($$t+$$d -gt $(FLASH_SIZE)) { Write-Output 'ERROR: Flash overflow!'; exit 1 };,) $(if $(strip $(RAM_SIZE)),if ($$d+$$b -gt $(RAM_SIZE)) { Write-Output 'ERROR: RAM overflow!'; exit 1 };,)"
endef
endif
else ifeq ($(V),1)
stm32_check_size = $(SIZE) "$@"
endif
