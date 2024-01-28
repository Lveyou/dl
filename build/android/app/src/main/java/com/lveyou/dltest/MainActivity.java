package com.lveyou.dltest;

import androidx.annotation.NonNull;
import androidx.appcompat.app.AppCompatActivity;
import androidx.core.app.ActivityCompat;

import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.res.AssetManager;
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

    public FileUtil _fileUtil;

    class MainView extends SurfaceView implements SurfaceHolder.Callback {
        Context _context;
        SurfaceHolder _holder;
        public MainView(Context context) {
            super(context);
            _context = context;
            _holder = this.getHolder();
            _holder.addCallback(this);
        }

        @Override
        public void surfaceChanged(SurfaceHolder holder, int format, int width,
                                   int height) {

        }

        @Override
        public void surfaceCreated(SurfaceHolder holder) {
            dl_android_main(_holder.getSurface(), _context.getAssets());
        }

        @Override
        public void surfaceDestroyed(SurfaceHolder holder) {
        }
    }
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        //setContentView(R.layout.activity_main);
        setContentView(new MainView(this));

        _fileUtil = new FileUtil(this);
        Log.i("dl", _fileUtil.GetPathPrivate());
        Log.i("dl", _fileUtil.GetPathStorage());
        Log.i("dl", _fileUtil.GetPathPublic());
    }

    //! 入口函数
    public native void dl_android_main(Surface surface, AssetManager assets);
}