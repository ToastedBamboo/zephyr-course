if("${RPI_PICO_DEBUG_ADAPTER}" STREQUAL "")
	set(RPI_PICO_DEBUG_ADAPTER "cmsis-dap")
endif()

board_runner_args(pyocd "--target=rp2040")

include(${ZEPHYR_BASE}/boards/common/pyocd.board.cmake)
