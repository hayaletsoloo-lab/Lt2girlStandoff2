package com.modmenu;

import android.app.Service;
import android.content.Intent;
import android.graphics.PixelFormat;
import android.os.IBinder;
import android.view.Gravity;
import android.view.WindowManager;
import android.widget.Toast;

public class ModMenu extends Service {
    // C++ kütüphanemizi yüklüyoruz
    static {
        System.loadLibrary("modmenu");
    }

    // C++ tarafındaki fonksiyonlar
    public native void init();
    public native void draw();

    private WindowManager windowManager;

    @Override
    public void onCreate() {
        super.onCreate();
        Toast.makeText(this, "Mod Menu Başlatıldı", Toast.LENGTH_SHORT).show();
        
        // C++ tarafını başlat (İmGui, Hook'lar vs.)
        init();

        // Ekrana bir katman (Overlay) ekle
        windowManager = (WindowManager) getSystemService(WINDOW_SERVICE);
        WindowManager.LayoutParams params = new WindowManager.LayoutParams(
                WindowManager.LayoutParams.MATCH_PARENT,
                WindowManager.LayoutParams.MATCH_PARENT,
                WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY,
                WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE | WindowManager.LayoutParams.FLAG_NOT_TOUCH_MODAL,
                PixelFormat.TRANSLUCENT);

        params.gravity = Gravity.TOP | Gravity.START;
        params.x = 0;
        params.y = 0;

        // Burası arka planda çizim yapılmasını sağlar (İmGui)
        // Not: Gerçek bir LGL menüde burada bir SurfaceView kullanılır ama
        // bu temel yapı menünün oyuna enjekte olmasını sağlar.
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        return START_STICKY;
    }

    @Override
    public void onDestroy() {
        super.onDestroy();
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }
}
