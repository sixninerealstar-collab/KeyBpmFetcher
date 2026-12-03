#pragma once
// ============================================================================
//  Config.h  -  ค่าที่แก้ได้โดยไม่ต้องแตะโค้ดส่วนอื่น
//  ลิงก์โซเชียล: ใส่ URL จริงในช่อง url (ต้องขึ้นต้นด้วย https://)
//  ถ้าปล่อยว่างไว้ ปุ่มจะกดได้ แต่จะแสดงข้อความ "ยังไม่ได้ตั้งลิงก์" แทนการเปิดเว็บ
// ============================================================================
namespace Config
{
    inline constexpr bool showIntro    = true;   // false = ข้าม Loading + Welcome
    inline constexpr int  minLoadingMs = 1800;   // เวลาแสดงหน้า Loading อย่างน้อย (มิลลิวินาที)

    struct Social { const char* platform; const char* handle; const char* url; };

    inline constexpr Social youtube { "YouTube", "LETSKI",          "https://www.youtube.com/@B3bybigslatt" };   // TODO: ใส่ลิงก์ช่อง YouTube
    inline constexpr Social spotify { "Spotify", "DBNXX",           "https://open.spotify.com/intl-th/artist/611rfQfF00WSRxJbMYSGFy?si=qPQWVMpTRDOz_JcMrIzbdw" };   // TODO: ใส่ลิงก์ศิลปิน Spotify
    inline constexpr Social tiktok  { "TikTok",  "let'ski.archive", "https://www.tiktok.com/@slattys3k" };   // TODO: ใส่ลิงก์ TikTok

    inline constexpr const char* madeBy   = "This Plugin is made by";
    inline constexpr const char* creator  = "LETSKI";
    inline constexpr const char* tagline  = "คนไทย ฝากไปกดติดตามกันด้วยครับ";
    inline constexpr const char* thanks   = "ขอบคุณที่ใช้ปลั๊กอินนี้นะครับ";
    inline constexpr const char* enterBtn = "เข้าสู่โปรแกรม";
    inline constexpr const char* noLink   = "ยังไม่ได้ตั้งลิงก์ (แก้ได้ที่ Source/Config.h)";
    inline constexpr const char* loadTip  = "Tip: ลากไฟล์เสียงมาวาง หรือกดปุ่ม \"ดึงเพลง + วิเคราะห์\" เพื่อหา BPM และ Key";
}
