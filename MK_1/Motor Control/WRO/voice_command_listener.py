import pvporcupine
import sounddevice as sd
import struct
import time
import queue
import json
from vosk import Model, KaldiRecognizer


class VoiceCommandListener:
    def __init__(self, access_key, vosk_model_path, keyword="jarvis", mic_index=None, wake_callback=None, command_callback=None):
        self.access_key = access_key
        self.keyword = keyword
        self.mic_index = mic_index
        self.wake_callback = wake_callback
        self.command_callback = command_callback

        self.porcupine = pvporcupine.create(
            access_key=self.access_key,
            keyword_paths=[pvporcupine.KEYWORD_PATHS[self.keyword]],
            sensitivities=[0.6]
        )

        self.model = Model(vosk_model_path)
        self.q = queue.Queue()

        self.stream = sd.RawInputStream(
            samplerate=self.porcupine.sample_rate,
            blocksize=self.porcupine.frame_length,
            dtype='int16',
            channels=1,
            callback=self._audio_callback,
            device=self.mic_index
        )

        self.listening = False

    def _audio_callback(self, indata, frames, time_info, status):
        if status:
            print("Mic warning:", status)
        pcm = struct.unpack_from("h" * self.porcupine.frame_length, indata)
        result = self.porcupine.process(pcm)
        if result >= 0:
            print("[Wake Word Detected]")
            if self.wake_callback:
                self.wake_callback()
            self._listen_for_command()

    def _listen_for_command(self, timeout=3):
        print("🎙️ Listening for command...")
        rec = KaldiRecognizer(self.model, 16000)

        with sd.RawInputStream(samplerate=16000, blocksize=8000, dtype='int16',
                               channels=1, callback=lambda indata, *args: self.q.put(bytes(indata)),
                               device=self.mic_index):
            start = time.time()
            transcript = ""

            while time.time() - start < timeout:
                if not self.q.empty():
                    data = self.q.get()
                    if rec.AcceptWaveform(data):
                        result = json.loads(rec.Result())
                        transcript += result.get("text", "") + " "

            final_text = transcript.strip()
            print(f"🗣️ Heard: {final_text}")
            if self.command_callback:
                self.command_callback(final_text)

    def start(self):
        self.listening = True
        self.stream.start()
        print(f"🎧 Passive wake word listener started for: '{self.keyword}'")

    def stop(self):
        self.listening = False
        self.stream.stop()
        self.porcupine.delete()
        print("🛑 Wake listener stopped.")
