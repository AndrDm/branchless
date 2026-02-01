REM g++ -shared -o gcc_dll.dll gcc_dll.cpp -DGCCDLL_EXPORTS
REM g++ -shared -o gcc_dll.dll gcc_dll.cpp -Wl,--out-implib,libintel.a -DGCCDLL_EXPORTS
REM slow:
REM g++ -shared -o gccdll.dll gcc_dll.cpp -Wl,--out-implib,gccdll.lib -DGCCDLL_EXPORTS
g++ -O3 -march=native -mtune=native -shared -o gccdll.dll gcc_dll.cpp -Wl,--out-implib,gccdll.lib -DGCCDLL_EXPORTS -flto