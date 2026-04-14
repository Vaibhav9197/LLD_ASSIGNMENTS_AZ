// 02-media-lsp-isp.cpp
// Messy starter: Fat interface + LSP surprises (violates ISP + LSP)

#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Player {
public:
    virtual ~Player() = default;
    virtual void play(const string& source) = 0;
    virtual void pause() = 0;
};
class RecordingPlayer  {
public:
        virtual ~RecordingPlayer() = default;
      virtual void record(const string& destination) = 0;  // many can't
};
class StreamingPlayer  {
public:
        virtual ~StreamingPlayer() = default;
         virtual void streamLive(const string& url) = 0;       // many can't
    };
class DownloadingPlayer  {
public:
        virtual ~DownloadingPlayer() = default;
         virtual void download(const string& sourceUrl) = 0;   // many can't
    };
class AudioPlayer : public Player, public DownloadingPlayer {
    bool playing{false};
public:
    void play(const string& source) override { (void)source; playing = true; }
    void pause() override { playing = false; }
    void download(const string& url) override { (void)url; /* pretend */ }
    bool isPlaying() const { return playing; }
};

class CameraStreamPlayer : public Player, public StreamingPlayer, public RecordingPlayer  {
    bool liveStarted{false};
    bool playing{false};
public:
    void play(const string& src) override {
        (void)src;
        playing = true;
    }
    void pause() override { playing = false; }
    void record(const string& dest) override { (void)dest; /* pretend */ }
    void streamLive(const string& url) override { (void)url; liveStarted = true; }
    bool isPlaying() const { return playing; }
    bool isLive() const { return liveStarted; }
};

int main() {
    AudioPlayer ap;
    ap.play("song.mp3");
    cout << "Audio playing: " << boolalpha << ap.isPlaying() << "\n";
    ap.pause();

    CameraStreamPlayer cam;
    cam.play("rtsp://camera");       // warning surprise
    cam.streamLive("rtsp://camera"); // required order
    cam.play("rtsp://camera");
    
    return 0;
}
