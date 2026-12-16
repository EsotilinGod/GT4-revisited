# GT4R Spec II Experimental · Cámara del piloto

Edición Android experimental para probar Gran Turismo 4 Spec II 1.10 Full, aplicado a una imagen de GT4 Online Public Beta NTSC (SCUS-97436). La aplicación de depuración se instala con el identificador `org.gt4revisited.gt4r.specii.wide.debug` y puede convivir con la edición experimental anterior. Para usar tu garaje en ambas ediciones, selecciona la misma carpeta externa en **Settings → Disc & saves → Save folder**.

El flujo **Compilar GT4R Spec II para Android** se ejecuta con un push a `gt4r-specii-build`. El artefacto `gt4r-specii-wide-android` contiene el APK de depuración y su suma SHA-256. Para compilar localmente con el SDK, JDK 21 y el motor compartido inicializado, ejecuta `sh tools/specii/build-android.sh`.

Al terminar la compilación, abre el último trabajo exitoso en Actions y descarga el artefacto `gt4r-specii-wide-android`. El ZIP del artefacto contiene `gt4r-specii-wide.apk` y `SHA256SUMS`.

La edición procede del [prototipo de aozerbe](https://github.com/matt-pulsipher/GT4-revisited/pull/332), fijado en `2976de84014c1d14ed96a0344325d4bc6e16f6d6`. El autor reportó arranque, carreras y premios en Linux. Esta rama agrega identidad propia, selección de disco para el perfil experimental, una prueba sintética de identificación y un flujo de compilación de Android.

## Cámara interior

Activa **Interior Camera** en las opciones de Spec II. En pista, pulsa el botón asignado a cambiar de vista hasta llegar a la cámara interior. Se añade al ciclo de cámaras y coloca el punto de vista a la altura de los ojos del piloto, en el asiento que define el modelo. El detalle visible depende del modelo del auto.

La cámara usa el interruptor que Spec II guarda en sus propios ajustes. La coincidencia visual con Spec II y el funcionamiento en un teléfono requieren una prueba en pista con la ISO parcheada.

[Instrucciones oficiales para aplicar el parche de Spec II](https://www.theadmiester.co.uk/specii/install.html)

## GT4R Spec II Wide

Con Interior Camera activada y confirmada con OK, pulsa CAM una vez desde el techo para ver la pista desde los ojos del piloto. Otra pulsación recupera el encuadre de Pilot. Eyes usa el asiento del modelo y un campo horizontal de 78° en 4:3. La cámara se desplaza 16 cm hacia atrás y 3 cm hacia abajo desde Eyes. Se inclina entre 8° y 13° según el volante, o 10° cuando falta su posición. Al mirar atrás recupera la posición original. La vista Wide utiliza el panel pequeño, que omite el indicador de turbo. Si falta el asiento se usa la posición interior estándar. La cámara conserva los brazos y guantes que el modelo dibuja, y oculta la cabeza del propio piloto. Muchos autos cerrados solo tienen una figura plana de cabeza y hombros. Véanse [las cámaras](formats/camera.md) y [los modelos de piloto](formats/model.md#the-driver-in-the-car-0x34).

En Android, si varios fotogramas tardan más de 18,5 ms, se reutiliza el mapa completo de reflejos de la carrocería en fotogramas alternos durante medio segundo. La medida se prolonga si continúa la carga. Se actualiza al cambiar el auto seguido, al avanzar 3 m desde la captura o al usar la cámara fotográfica. Puede reducir la fluidez de los reflejos. El ritmo de la simulación se mantiene.

Para comparar, usa el mismo circuito, auto, vista y resolución en Pilot y Eyes. Compara los FPS en la segunda vuelta, especialmente al pasar por la misma zona con rivales. La prueba sintética de tools/specii/test-eyes.cpp verifica geometría y cadencia de los reflejos, sin medir el rendimiento del dispositivo.
