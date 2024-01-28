package com.lveyou.dltest;

import androidx.annotation.NonNull;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.app.ActivityCompat;

import android.Manifest;
import android.content.Context;
import android.os.Bundle;
import android.os.Environment;
import android.util.Log;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;

import java.io.File;
import java.util.Objects;

public class MainActivity extends AppCompatActivity {

    // Used to load the 'dltest' library on application startup.
    static {
        System.loadLibrary("dltest");
        Log.i("dl", "加载dl库完成！");
    }

    class MainView extends SurfaceView implements SurfaceHolder.Callback {
        SurfaceHolder _holder;
        public MainView(Context context) {
            super(context);
            _holder = this.getHolder();
            _holder.addCallback(this);
        }

        @Override
        public void surfaceChanged(SurfaceHolder holder, int format, int width,
                                   int height) {

        }

        @Override
        public void surfaceCreated(SurfaceHolder holder) {
            dl_android_main(_holder.getSurface());
        }

        @Override
        public void surfaceDestroyed(SurfaceHolder holder) {
        }
    }
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

		// 权限申请
        ActivityCompat.requestPermissions(this,
                new String[]{
                        Manifest.permission.WRITE_EXTERNAL_STORAGE,
                        Manifest.permission.READ_EXTERNAL_STORAGE,
                }, 0);

        //setContentView(R.layout.activity_main);
        setContentView(new MainView(this));
    }

    //! 入口函数
    public native void dl_android_main(Surface surface);

    //! 返回外部私有目录
    public String GetPathStorage() {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = this.getExternalFilesDir(null);
        return dir.toString();
    }
    //! 返回内部目录
    public String GetPathPrivate() {
        File dir = this.getFilesDir();
        return dir.toString();
    }
    //! 返回公共目录
    public String GetPathPublic() {
        String StorageState = Environment.getExternalStorageState();
        if(!Objects.equals(StorageState, "mounted"))
            return "";
        File dir = Environment.getExternalStorageDirectory();
        return dir.toString();
    }
}