<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="struct">
    <name>tts::adapter</name>
    <filename>structtts_1_1adapter.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::as_integer</name>
    <filename>structtts_1_1as__integer.html</filename>
    <templarg>typename G</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>as_integer</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>ab3f4db689fde8d09624bcf3a6efe5bfd</anchor>
      <arglist>(G g)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>a17b4b7f70b48616b23356941b04957f5</anchor>
      <arglist>(tts::type&lt; D &gt;, auto... args)</arglist>
    </member>
    <member kind="variable">
      <type>G</type>
      <name>generator_</name>
      <anchorfile>structtts_1_1as__integer.html</anchorfile>
      <anchor>afd4fc8ca7d5605a9abfe3753c394ef80</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::as_signed_integer</name>
    <filename>structtts_1_1as__signed__integer.html</filename>
    <templarg>typename G</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>as_signed_integer</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>a3626ad77423c09bb1c29008ec08cd78d</anchor>
      <arglist>(G g)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>af9588a5d0b09ae61c115a19cf7bd3fa7</anchor>
      <arglist>(tts::type&lt; D &gt;, auto... args)</arglist>
    </member>
    <member kind="variable">
      <type>G</type>
      <name>generator_</name>
      <anchorfile>structtts_1_1as__signed__integer.html</anchorfile>
      <anchor>ad3905c5cbbcfd2c6b018ac2764c53347</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::base_type</name>
    <filename>structtts_1_1base__type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="class">
    <name>tts::bench::basic_benchmark</name>
    <filename>classtts_1_1bench_1_1basic__benchmark.html</filename>
    <templarg>typename Traits</templarg>
    <member kind="function">
      <type>void</type>
      <name>add</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>a7f2a296a4248ff70fa30fe4773e38abf</anchor>
      <arglist>(Name const &amp;row_name, Func func, Values const &amp;... values)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>basic_benchmark</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>ae5654ac818e51de5f3d2d18daf928fd6</anchor>
      <arglist>(Name const &amp;title, std::size_t epochs=101, std::size_t warmup=100, std::size_t repetitions=5)</arglist>
    </member>
    <member kind="function">
      <type>tts::buffer&lt; measurement &gt;</type>
      <name>run</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>a858b589af4c75cb1e319dc1c234846cd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~basic_benchmark</name>
      <anchorfile>classtts_1_1bench_1_1basic__benchmark.html</anchorfile>
      <anchor>ab3e89e87e42cb0fad8b48dc0cdf84a02</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::between</name>
    <filename>structtts_1_1between.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>between</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a397a5181c39e7788c39e9384b6eaf9e8</anchor>
      <arglist>(T first, U last)</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a08f1bc8f7589f2b83c7796e02df2b3df</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a308f1c024938c4e888e9e73a1d199d00</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto sz, auto...) const</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>first_</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a51ecde7f800c2a5a933290a2ea257379</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>last_</name>
      <anchorfile>structtts_1_1between.html</anchorfile>
      <anchor>a42bf761d48302f1fdb3f9e034a2dac60</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::boolean_type</name>
    <filename>structtts_1_1boolean__type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="class">
    <name>tts::buffer</name>
    <filename>classtts_1_1buffer.html</filename>
    <templarg>typename T</templarg>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>af8651b88c7b42b5f73f6f7d642006d1c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>aa60ad1f03efb463656a4a7fe9bb35449</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ae2437eb7baf3576d9396678f8e798836</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ac992725defa1e6fa76f0e58731d5f7e9</anchor>
      <arglist>(std::initializer_list&lt; T &gt; init)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a23a1ddd7c85bf196ce19d76056f210da</anchor>
      <arglist>(std::size_t n)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>buffer</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>af82cca5c309228f60c570cde5c49bb88</anchor>
      <arglist>(std::size_t n, T val)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>capacity</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>aa873db574676d92140061dd89eef56d6</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>T *</type>
      <name>data</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a91dc13e3e0354420c384563541e788d8</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>T const *</type>
      <name>data</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ac08ed0edfdf420aa58cf941ae1cef393</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emplace_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a3b9d6bb5f6879c45e4246f76a298ea44</anchor>
      <arglist>(Args &amp;&amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>empty</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a09030431c2b9fb934a5aff5233790abf</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a846642104f69aba0ebd5793f848ba35f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ac83576ea10b6e7124d569dceb4b8321f</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>T &amp;</type>
      <name>operator[]</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a16bb97497a7b72c8b557d405b02a3c46</anchor>
      <arglist>(std::size_t i)</arglist>
    </member>
    <member kind="function">
      <type>T const &amp;</type>
      <name>operator[]</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a419312c688fdd1620bd39bf6ed3972f4</anchor>
      <arglist>(std::size_t i) const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>push_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a1102429b30e8d5fc1ad8a79923063c92</anchor>
      <arglist>(T &amp;&amp;value)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>push_back</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>a1d4d08c12f9b782bb5f3a8ca7bf426cd</anchor>
      <arglist>(T const &amp;value)</arglist>
    </member>
    <member kind="function">
      <type>std::size_t</type>
      <name>size</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>ac25c18c3d169ae92336630dff72d3eb5</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>classtts_1_1buffer.html</anchorfile>
      <anchor>af75f16597b69f0ac2768ff4098eadfaa</anchor>
      <arglist>(buffer &amp;other) noexcept</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::cartesian_product</name>
    <filename>structtts_1_1cartesian__product.html</filename>
    <templarg>typename L1</templarg>
    <templarg>typename L2</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::colorized_sink</name>
    <filename>structtts_1_1colorized__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a806ad2d30a231df71c134781b1eb6ab6</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aeab503254af214d6ce09abe1c638e18c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>ae296d9f78a31916ca50674f5fb9579b5</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a7d8e1ff290e994f3234505c6cb59f1df</anchor>
      <arglist>(text const &amp;, counter) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a3c3ef6b51cda844cfa59416317728a43</anchor>
      <arglist>(counter fail_count, counter invalid_count) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>ad4fdd1ab9f9f5dbbe6c6a41a9bdb3944</anchor>
      <arglist>(outcome kind, counter count, counter total) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a4d1a6e85690ba44511e67daa5409a019</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>aae180344a2ee12d4a12e4f745dae2cc6</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1colorized__sink.html</anchorfile>
      <anchor>a5cb5722659d032485fe2d2d7042f6470</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::comparison</name>
    <filename>structtts_1_1comparison.html</filename>
    <templarg>typename L</templarg>
    <templarg>typename R</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::conversion</name>
    <filename>structtts_1_1conversion.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename V</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::bench::default_traits</name>
    <filename>structtts_1_1bench_1_1default__traits.html</filename>
    <member kind="function" static="yes">
      <type>static std::size_t</type>
      <name>batch</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>af91ce8d345a4de417ebbae35dac43efd</anchor>
      <arglist>(tts::type&lt; Row &gt;)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static tts::text</type>
      <name>environment</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>a4bd1e37c49ee74a017c09ce2e75e9a57</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Buffer const &amp;</type>
      <name>input</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>a75b586da519781651c1637687af372ee</anchor>
      <arglist>(tts::type&lt; Row &gt;, Buffer const &amp;values)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static tts::text</type>
      <name>unit</name>
      <anchorfile>structtts_1_1bench_1_1default__traits.html</anchorfile>
      <anchor>a1ed948435c22a9a62e9c2f129e56b8dd</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::diagnostics_sink</name>
    <filename>structtts_1_1diagnostics__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a15356d5ab0183990f681e07ba15b5b03</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aeab503254af214d6ce09abe1c638e18c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a792e71f757af9d2e70be378b4097fd64</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a01807f185bf443ea1a0541921d1f7f72</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ab4b52429ab286349a0403f88958cbceb</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a685b99b955ba1049eb084e90de606b27</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1diagnostics__sink.html</anchorfile>
      <anchor>a0463defe1e87083fbcad932cf3191cf3</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::display</name>
    <filename>structtts_1_1display.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::enumeration</name>
    <filename>structtts_1_1enumeration.html</filename>
    <templarg>typename T</templarg>
    <member kind="function" static="yes">
      <type>static constexpr std::uint64_t</type>
      <name>index</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>a66bf9a2ba8729e42c2c57c169fcb4f91</anchor>
      <arglist>(T v) noexcept</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static constexpr T</type>
      <name>value</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>a1c799509ef80963c0795da7a4993bfb4</anchor>
      <arglist>(std::uint64_t i) noexcept</arglist>
    </member>
    <member kind="variable" static="yes">
      <type>static constexpr std::uint64_t</type>
      <name>last</name>
      <anchorfile>structtts_1_1enumeration.html</anchorfile>
      <anchor>ac8b180d8a9e17890fa392ea8621c09af</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::filter</name>
    <filename>structtts_1_1filter.html</filename>
    <templarg>template&lt; typename &gt; typename Pred</templarg>
    <templarg>typename Type</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::gathering_sink</name>
    <filename>structtts_1_1gathering__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a9124eaa6eed5ab0702d2a16e2ccacc66</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a6c8880d803778193c99a7b95d877a1d1</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text const &amp;</type>
      <name>content</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a9d2a181f4d6a9d95c9e8ff008b0120d2</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a4d2de4a99c8f613124b9457231a7c142</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a004222a1ffb1316cab23fa7c17d67de4</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aeab503254af214d6ce09abe1c638e18c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a81ed096099acf5015d76fb31eff4acff</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a01807f185bf443ea1a0541921d1f7f72</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ab4b52429ab286349a0403f88958cbceb</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a685b99b955ba1049eb084e90de606b27</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1gathering__sink.html</anchorfile>
      <anchor>a5c262543e72018b6795d69fc939fb6cc</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::generation</name>
    <filename>structtts_1_1generation.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::is_randoms</name>
    <filename>structtts_1_1is__randoms.html</filename>
    <templarg>typename G</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::json_sink</name>
    <filename>structtts_1_1json__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>afd20e61e1ad28e22d99602472be4e014</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a1cc5ede76e87da13226b9d41c3e656fd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>adc7759b861e843d8bb0211ee49ed1f9b</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a9862535380285bcb51f648e5d6b560da</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>ac23a903b273bcf41c77366c8e284cac0</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a81ed096099acf5015d76fb31eff4acff</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a69bfa3afc19c8a5c841639b4178d6af9</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a40aee876bfe88d59aaa11ff4920fbfa0</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a7a4718e090e3705de645995bc694e8c3</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a203af9c71c4c3c587acb118b5eaa75b7</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1json__sink.html</anchorfile>
      <anchor>a6aa68da36c195e4132a21bdea1c8505b</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::junit_sink</name>
    <filename>structtts_1_1junit__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>aba10c391b306796c68ff3e7fcb110edb</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a087cc19fede7a034228f51ee60453b96</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a42510e478691369dc3912f7da8dbfb50</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>af6cbe0581e3884e07f9d9446761b25c8</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a27aee3352949c1bc60913e4bcef6a25d</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a81ed096099acf5015d76fb31eff4acff</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a5988d09b37fca392117401c29148c4cb</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a137c8f27622b9e2aaa15b7b8d9097f11</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>ab4b98b32f4dd23477c55f5e88715f45f</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>ab5d0a17b947795ced19c5213d00cc018</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1junit__sink.html</anchorfile>
      <anchor>a7f7005d32ace753ed70100cc5595197f</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::limits_set</name>
    <filename>structtts_1_1limits__set.html</filename>
    <templarg>typename T</templarg>
    <member kind="typedef">
      <type>T</type>
      <name>type</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>abc29ecc64c06fee06a69ac73482b0d98</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>inf</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a35108ac0b3267624fe16db0f96ea3b21</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>maxflint</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a66829894b6f7e94e4a2d7276a344bae7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mindenormal</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a77135a466d780a033552fb29466acb95</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>minf</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a9857728327fd7f01dd204c932c96bb5f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mone</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a9bc90b94f194bdef2e44f92abfa969e7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>mzero</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ae140017665985f89f74495c18e863a06</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>nan</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>af7d91cf5e7da3610836f788856134047</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>one</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a623e066d2a8cda4557dc9f22a0038d89</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>smallestposval</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a5b483651641046d1a5bdd3360586d564</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>valmax</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>ab50fbdc8526c1367cc8de30c6a57a92f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>valmin</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a6c0af4b86225bb03526754c503d48b0f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>zero</name>
      <anchorfile>structtts_1_1limits__set.html</anchorfile>
      <anchor>a54367543eda33e44287a8b078e2cbeb7</anchor>
      <arglist></arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>limits</name>
      <anchorfile>group__tts__limits.html</anchorfile>
      <anchor>ga5bdd075a33a6dcabef5e5d7e33299727</anchor>
      <arglist>(tts::type&lt; T &gt;)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::logicals</name>
    <filename>structtts_1_1logicals.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>constexpr</type>
      <name>logicals</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>a1fca4b7905faea76ba753b13004ea62e</anchor>
      <arglist>(T v, U k)</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>ad2c75cdcdec47b0653fcccbfbb1c6aa0</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>ab45828223021ce8e777620f8434dc5b2</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto...) const</arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>range</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>a897f81f11d8a9bf4498e11b0b71481c5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1logicals.html</anchorfile>
      <anchor>a1b3c021bf06e2aae67941ac04d2ceb39</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::bench::measurement</name>
    <filename>structtts_1_1bench_1_1measurement.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>error</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a9b04a87eca46ecb476c7172ca5557707</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>fastest</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>abe46cd46c312b7bb2c9f9148f8e25d6e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>slowest</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a2addfd3c79d805832d66f6f91f6cec8d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a4e8bfaadf569de11bb008313fad248de</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup_max</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>ab397d208e60f40228fb2063a5c2b8ade</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>speedup_min</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a5db7529068774ec8faff8b719f3f7208</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>time</name>
      <anchorfile>structtts_1_1bench_1_1measurement.html</anchorfile>
      <anchor>a3b943d64a9b35fe33ccf484e71278336</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::options</name>
    <filename>structtts_1_1options.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>is_valid</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>ac8155f76d1b47eeddc7594fb2682090b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a8a7749b4f27e452561ac66b689c87d5d</anchor>
      <arglist>(Flags... fs) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>operator[]</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a0eab710faf43ec53f037b07c4d94cead</anchor>
      <arglist>(char const *f) const</arglist>
    </member>
    <member kind="function">
      <type>T</type>
      <name>value</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a5d81b726f243339369a0ec200ff47e39</anchor>
      <arglist>(Flags... fs) const</arglist>
    </member>
    <member kind="function">
      <type>T</type>
      <name>value</name>
      <anchorfile>structtts_1_1options.html</anchorfile>
      <anchor>a2a8bd8d2664640331cea88043df3c319</anchor>
      <arglist>(T that, Flags... fs) const</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>tts::output_handler</name>
    <filename>classtts_1_1output__handler.html</filename>
    <member kind="function">
      <type>void</type>
      <name>assertion_failed</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a6782aab6fbb564e637cd769e9e9f1c44</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ad976b36d7b17185e34df88b81fadad3d</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a76252835b1ef185ad29e4bcda75caab5</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>output_handler</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>af9136631b1485d7dde14f729368f91ab</anchor>
      <arglist>(output_sink &amp;s=default_sink())</arglist>
    </member>
    <member kind="function">
      <type>output_sink &amp;</type>
      <name>sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>abea2abab38f19fb2cbecab986a18d7d3</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a18bdc2a08396ba4646b54ffc2786eef7</anchor>
      <arglist>(output_sink &amp;s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a5e942d8b8ca929021522d3dec6b44f0b</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_finished</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a8eb35aeb27acdb9a2bc8197c2ce5b163</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_metric</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a3a0d8e1dee8108e6a8ccca0ddff30a79</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ad37b9ef987d8ca0f209329f047473fd2</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a4901ee7fdab3ead6e5b5d8fcbe63ea11</anchor>
      <arglist>(text const &amp;name)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a55ecc437d26dc421a6c410ee1ac890cb</anchor>
      <arglist>(char const *format, Args const &amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>adb5821cd9941eb02015b603adad21f75</anchor>
      <arglist>(char const *s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>aeb3b543499bba1f7a3f834c1ede258c4</anchor>
      <arglist>(text const &amp;t)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>aad23d3ed5c47930796b7ad6baa8c6d3d</anchor>
      <arglist>(char const *format, Args const &amp;... args)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>addf3ae46dc858d1ae9bda3858c523083</anchor>
      <arglist>(char const *s)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>writeln</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>a1420b5c7e012e043872c5ef58367be0c</anchor>
      <arglist>(text const &amp;t=text {})</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static stdout_sink &amp;</type>
      <name>default_sink</name>
      <anchorfile>classtts_1_1output__handler.html</anchorfile>
      <anchor>ae3e6642f0bda714bdd8712a91650d1eb</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::output_sink</name>
    <filename>structtts_1_1output__sink.html</filename>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a9124eaa6eed5ab0702d2a16e2ccacc66</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aeab503254af214d6ce09abe1c638e18c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a81ed096099acf5015d76fb31eff4acff</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a01807f185bf443ea1a0541921d1f7f72</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ab4b52429ab286349a0403f88958cbceb</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a685b99b955ba1049eb084e90de606b27</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>write</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ab46511dfaa6b2693d7003064c93f9060</anchor>
      <arglist>(text const &amp;t)=0</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::precision</name>
    <filename>structtts_1_1precision.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::ramp</name>
    <filename>structtts_1_1ramp.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a230fe6e51fc3b1e08b477f3ebd9caad9</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>ae01ed8f392c19767a90be8efddc69b4b</anchor>
      <arglist>(tts::type&lt; D &gt;, auto idx, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>ramp</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a57da06ddf390199c2f22d140852fbb27</anchor>
      <arglist>(T s)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>ramp</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a469196db8084ec118af3d46a36c780ba</anchor>
      <arglist>(T s, U st)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a36708b6a10a759adf2157be719ceec58</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>step</name>
      <anchorfile>structtts_1_1ramp.html</anchorfile>
      <anchor>a893a6abac5cb55daad63de7e360e2dfa</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::random_bits</name>
    <filename>structtts_1_1random__bits.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1random__bits.html</anchorfile>
      <anchor>a41d41e9894a64aef6458417df0f84e9c</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::random_shift</name>
    <filename>structtts_1_1random__shift.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1random__shift.html</anchorfile>
      <anchor>a8e0d7cfeff06d7d1253d130ef7c717c9</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...) const</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::randoms</name>
    <filename>structtts_1_1randoms.html</filename>
    <templarg>typename Mn</templarg>
    <templarg>typename Mx</templarg>
    <member kind="typedef">
      <type>void</type>
      <name>random_type</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>afdc758067e798f5463c04805bb973a21</anchor>
      <arglist></arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>check</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a9dca2d567551192191096557a1c70b8a</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a88515e62017d8858e10986c9e5a43c4b</anchor>
      <arglist>(tts::type&lt; D &gt; t, auto...)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>randoms</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>a830a0fd347e44ceb85b4e498c4886eca</anchor>
      <arglist>(Mn mn, Mx mx)</arglist>
    </member>
    <member kind="variable">
      <type>Mx</type>
      <name>maxi</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>afa846b0d12a0947811e4cd0e382cb1fd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Mn</type>
      <name>mini</name>
      <anchorfile>structtts_1_1randoms.html</anchorfile>
      <anchor>ae1bf2c339c424777600df79b651c977a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::rebuild</name>
    <filename>structtts_1_1rebuild.html</filename>
    <templarg>tts_implementation_defined Seq</templarg>
    <templarg>typename U</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::reverse_ramp</name>
    <filename>structtts_1_1reverse__ramp.html</filename>
    <templarg>typename T</templarg>
    <templarg>typename U</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a0a296893378dbeb88fdf70c152b82be7</anchor>
      <arglist>(tts::type&lt; D &gt;) const</arglist>
    </member>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>af11b6ee605fb6d2569e478b7f20bbf53</anchor>
      <arglist>(tts::type&lt; D &gt;, I idx, auto sz, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>reverse_ramp</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>ab4160579a0c45d60814fa41c7e2495b2</anchor>
      <arglist>(T s)</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>reverse_ramp</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a57dffc25c1436062bdd02dbe15019045</anchor>
      <arglist>(T s, U st)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>start</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>ab1926d9c1e6129033a18aad0baadee7a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>U</type>
      <name>step</name>
      <anchorfile>structtts_1_1reverse__ramp.html</anchorfile>
      <anchor>a59c10c076c5df307717e6b758745abd0</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>tts::scoped_sink</name>
    <filename>classtts_1_1scoped__sink.html</filename>
    <member kind="function">
      <type></type>
      <name>scoped_sink</name>
      <anchorfile>classtts_1_1scoped__sink.html</anchorfile>
      <anchor>a9305cf1fca0500167abb89c53e176f1c</anchor>
      <arglist>(output_sink &amp;s)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::stdout_sink</name>
    <filename>structtts_1_1stdout__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a9124eaa6eed5ab0702d2a16e2ccacc66</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>aeab503254af214d6ce09abe1c638e18c</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1stdout__sink.html</anchorfile>
      <anchor>aef426f5b59aa7606833c7b3704494ad1</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a01807f185bf443ea1a0541921d1f7f72</anchor>
      <arglist>(text const &amp;reason, counter not_run)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>ab4b52429ab286349a0403f88958cbceb</anchor>
      <arglist>(text const &amp;title, bool passed, bool invalid, nanoseconds duration_ns)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a685b99b955ba1049eb084e90de606b27</anchor>
      <arglist>(text const &amp;title)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1stdout__sink.html</anchorfile>
      <anchor>a632effef57bc8f6680ac7927525f7b31</anchor>
      <arglist>(text const &amp;t) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::tap_sink</name>
    <filename>structtts_1_1tap__sink.html</filename>
    <base>tts::output_sink</base>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>assertion_failed</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a9124eaa6eed5ab0702d2a16e2ccacc66</anchor>
      <arglist>(text const &amp;location, text const &amp;message, bool fatal)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>clear</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>adf7651758a0da8c0e813b53dacec8356</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>ad5e25cdee27327fd819e76af711e31a6</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>dump</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a84ca0493f51619330fc93bb995b8b4f5</anchor>
      <arglist>(output_sink &amp;target)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>finish</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a53e7fab0a5ac918a2ba72f4ac07e0c73</anchor>
      <arglist>() override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>flush</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a81ed096099acf5015d76fb31eff4acff</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>render</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a56cb72dd1c63ce2f714c612f34bd8b9a</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>suite_aborted</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>aa8840f6887443505cd8d1a03362052c7</anchor>
      <arglist>(text const &amp;reason, counter not_run) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_finished</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a93ecd014f08d52424d7b412427bb3891</anchor>
      <arglist>(counter fail_count, counter invalid_count)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual void</type>
      <name>suite_metric</name>
      <anchorfile>structtts_1_1output__sink.html</anchorfile>
      <anchor>a0ed25ae56447e2f760fd685a94ff007e</anchor>
      <arglist>(outcome kind, counter count, counter total)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_finished</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>a329e1f564ea8588a5a45b20bc18ff2f7</anchor>
      <arglist>(text const &amp;name, bool passed, bool invalid, nanoseconds duration_ns) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>test_started</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>af2ebac69c73a053c86420fa28d32b662</anchor>
      <arglist>(text const &amp;name) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>write</name>
      <anchorfile>structtts_1_1tap__sink.html</anchorfile>
      <anchor>aaf99a598457ca716548be7e144392ef4</anchor>
      <arglist>(text const &amp;) override</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::text</name>
    <filename>structtts_1_1text.html</filename>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a3318b2e2a1e352e19ee7e3b26f0bd24e</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>begin</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5e0c31a5270a9d660d013bbec9d95f2b</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>char const *</type>
      <name>data</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a1bed9847e3611c55dd670a502cedc93d</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a68a1f4b5a83dfef5a6c4ce929376edee</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>decltype(auto)</type>
      <name>end</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a27812392b0e3cfabc8944ba3edc6e918</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>is_empty</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a179150a2fec58fe69d3cfecefd034842</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>ac14b492db7e2f184e2f2d25a7f1ccdac</anchor>
      <arglist>(text const &amp;other) const</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator+=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aff9e4812e78307ed288f044575d60586</anchor>
      <arglist>(char const *other)</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator+=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>ac229fb794ee24caf1c1829e53da68bef</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a9cbef17a36a80da358be2cfebdc57496</anchor>
      <arglist>(text &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type>text &amp;</type>
      <name>operator=</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a8bc9cf2f63accfa8938fb597d26067f1</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type>size_t</type>
      <name>size</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a717e8bad55cb2c4b9cc969335bb59b58</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>swap</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>ab5678b661ead194b1045172bee5e8b96</anchor>
      <arglist>(text &amp;o) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a9f145d97347d401600c729daa6db7016</anchor>
      <arglist>()=default</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5787c3819b6eeed89065a37df33f5af7</anchor>
      <arglist>(char const *format,...)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>aae99c638e7a882ae6a57bc84a1229a5a</anchor>
      <arglist>(char const *ptr)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5b915ebebca894fba4802d64936b6d47</anchor>
      <arglist>(text &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>ab95c0e58193d02e295ec8123775e6feb</anchor>
      <arglist>(text const &amp;other)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~text</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a3d2428a18170d89744f048ba757559e0</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="friend">
      <type>friend OS &amp;</type>
      <name>operator&lt;&lt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a4200922544af112763d493c8021e7d3c</anchor>
      <arglist>(OS &amp;os, text const &amp;t)</arglist>
    </member>
    <member kind="friend">
      <type>friend auto</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a899617a31b5a1a6ec53f3f8bb828fdc2</anchor>
      <arglist>(text const &amp;a, char const (&amp;b)[N]) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend std::strong_ordering</type>
      <name>operator&lt;=&gt;</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a5017f7f566c30b51b64afc273cd328ec</anchor>
      <arglist>(text const &amp;a, text const &amp;b) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend bool</type>
      <name>operator==</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a967b4381d08628f186cc61daa1214f00</anchor>
      <arglist>(text const &amp;a, char const *b) noexcept</arglist>
    </member>
    <member kind="friend">
      <type>friend bool</type>
      <name>operator==</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a80ccce1207f2c1cbee1e0def444710af</anchor>
      <arglist>(text const &amp;a, text const &amp;b) noexcept</arglist>
    </member>
    <member kind="function">
      <type>auto</type>
      <name>operator&quot;&quot;_txt</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a0e28c364859401832d0b74cbcb76b675</anchor>
      <arglist>(char const *ptr, std::size_t sz)</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>acf4efc24106aeb989f7e13c665d24f17</anchor>
      <arglist>(char const *lhs, text const &amp;rhs)</arglist>
    </member>
    <member kind="function">
      <type>text</type>
      <name>operator+</name>
      <anchorfile>structtts_1_1text.html</anchorfile>
      <anchor>a42497ddde946895eaf82598839ce941d</anchor>
      <arglist>(text const &amp;lhs, char const *rhs)</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>tts::type</name>
    <filename>structtts_1_1type.html</filename>
    <templarg>typename T</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::types</name>
    <filename>structtts_1_1types.html</filename>
    <templarg>typename... Ts</templarg>
  </compound>
  <compound kind="struct">
    <name>tts::value</name>
    <filename>structtts_1_1value.html</filename>
    <templarg>typename T</templarg>
    <member kind="function">
      <type>D</type>
      <name>operator()</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>ab98b56956b5f1cae499cbf3d4a316842</anchor>
      <arglist>(tts::type&lt; D &gt;, auto...) const</arglist>
    </member>
    <member kind="function">
      <type>constexpr</type>
      <name>value</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>aa0087ebe6d377fd3c8567976e88d72c6</anchor>
      <arglist>(T v)</arglist>
    </member>
    <member kind="variable">
      <type>T</type>
      <name>seed</name>
      <anchorfile>structtts_1_1value.html</anchorfile>
      <anchor>a8fde03a9aa8e05ab1e4702e1ad2e9439</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-basic</name>
    <title>Basic Tests Macros</title>
    <filename>group__test-basic.html</filename>
    <subgroup>tts_constexpr_expect</subgroup>
    <subgroup>tts_constexpr_expect_not</subgroup>
    <subgroup>tts_expect</subgroup>
    <subgroup>tts_expect_not</subgroup>
    <subgroup>tts_fail</subgroup>
    <subgroup>tts_fatal</subgroup>
    <subgroup>tts_pass</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-benchmarks</name>
    <title>Benchmark Utilities</title>
    <filename>group__tools-benchmarks.html</filename>
    <subgroup>tts_register_benchmark</subgroup>
    <subgroup>tts_bench_benchmark</subgroup>
    <subgroup>tts_bench_convert</subgroup>
    <subgroup>tts_bench_random</subgroup>
    <subgroup>tts_bench_roll</subgroup>
    <subgroup>tts_bench_size</subgroup>
    <class kind="class">tts::bench::basic_benchmark</class>
    <class kind="class">tts::buffer</class>
    <class kind="struct">tts::bench::default_traits</class>
    <class kind="struct">tts::bench::measurement</class>
  </compound>
  <compound kind="group">
    <name>tools-comparison</name>
    <title>Comparison Utilities</title>
    <filename>group__tools-comparison.html</filename>
    <class kind="struct">tts::comparison</class>
  </compound>
  <compound kind="group">
    <name>tools-config</name>
    <title>Configuration Utilities</title>
    <filename>group__tools-config.html</filename>
    <subgroup>tts_arguments</subgroup>
    <subgroup>tts_is_detailed</subgroup>
    <subgroup>tts_is_quiet</subgroup>
    <subgroup>tts_is_verbose</subgroup>
    <class kind="struct">tts::options</class>
  </compound>
  <compound kind="group">
    <name>customization-points</name>
    <title>Customization Points</title>
    <filename>group__customization-points.html</filename>
    <subgroup>tts_custom_driver_function</subgroup>
    <subgroup>tts_main</subgroup>
    <subgroup>tts_register_sink</subgroup>
    <subgroup>tts_initialize</subgroup>
    <subgroup>tts_report</subgroup>
    <subgroup>tts_set_abort_handler</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_generators</name>
    <title>Data Generation Utilities</title>
    <filename>group__tts__generators.html</filename>
    <subgroup>tools-generators-class</subgroup>
    <subgroup>tools-generators-custom</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-generators-class</name>
    <title>Data Generators</title>
    <filename>group__tools-generators-class.html</filename>
    <subgroup>tts_is_randoms_v</subgroup>
    <subgroup>tts_limits</subgroup>
    <subgroup>tts_sample</subgroup>
    <subgroup>tts_sweep</subgroup>
    <class kind="struct">tts::as_integer</class>
    <class kind="struct">tts::as_signed_integer</class>
    <class kind="struct">tts::between</class>
    <class kind="struct">tts::is_randoms</class>
    <class kind="struct">tts::limits_set</class>
    <class kind="struct">tts::logicals</class>
    <class kind="struct">tts::ramp</class>
    <class kind="struct">tts::random_bits</class>
    <class kind="struct">tts::random_shift</class>
    <class kind="struct">tts::randoms</class>
    <class kind="struct">tts::reverse_ramp</class>
    <class kind="struct">tts::value</class>
  </compound>
  <compound kind="group">
    <name>tools-generators-custom</name>
    <title>Data Generators Customization Points</title>
    <filename>group__tools-generators-custom.html</filename>
    <subgroup>tts_convert_as</subgroup>
    <subgroup>tts_produce</subgroup>
    <class kind="struct">tts::base_type</class>
    <class kind="struct">tts::boolean_type</class>
    <class kind="struct">tts::conversion</class>
    <class kind="struct">tts::enumeration</class>
    <class kind="struct">tts::generation</class>
    <class kind="struct">tts::rebuild</class>
  </compound>
  <compound kind="group">
    <name>test-exceptions</name>
    <title>Exception Tests Macros</title>
    <filename>group__test-exceptions.html</filename>
    <subgroup>tts_no_throw</subgroup>
    <subgroup>tts_throw</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-sinks</name>
    <title>Output Sink Classes</title>
    <filename>group__tools-sinks.html</filename>
    <class kind="struct">tts::colorized_sink</class>
    <class kind="struct">tts::diagnostics_sink</class>
    <class kind="struct">tts::json_sink</class>
    <class kind="struct">tts::junit_sink</class>
    <class kind="struct">tts::tap_sink</class>
  </compound>
  <compound kind="group">
    <name>tools-output</name>
    <title>Output Utilities</title>
    <filename>group__tools-output.html</filename>
    <subgroup>tools-sinks</subgroup>
    <subgroup>tts_counter</subgroup>
    <subgroup>tts_nanoseconds</subgroup>
    <subgroup>tts_outcome</subgroup>
    <subgroup>tts_output</subgroup>
    <class kind="struct">tts::gathering_sink</class>
    <class kind="class">tts::output_handler</class>
    <class kind="struct">tts::output_sink</class>
    <class kind="class">tts::scoped_sink</class>
    <class kind="struct">tts::stdout_sink</class>
  </compound>
  <compound kind="group">
    <name>test-precision</name>
    <title>Precision Tests Macros</title>
    <filename>group__test-precision.html</filename>
    <subgroup>tts_absolute_equal</subgroup>
    <subgroup>tts_ieee_equal</subgroup>
    <subgroup>tts_relative_equal</subgroup>
    <subgroup>tts_ulp_equal</subgroup>
    <subgroup>tts_ulp_range_check</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-precision</name>
    <title>Precision Utilities</title>
    <filename>group__tools-precision.html</filename>
    <subgroup>tts_absolute_check</subgroup>
    <subgroup>tts_ieee_check</subgroup>
    <subgroup>tts_relative_check</subgroup>
    <subgroup>tts_ulp_check</subgroup>
    <class kind="struct">tts::adapter</class>
    <class kind="struct">tts::precision</class>
  </compound>
  <compound kind="group">
    <name>test-relation</name>
    <title>Relation Tests Macros</title>
    <filename>group__test-relation.html</filename>
    <subgroup>tts_bit_equal</subgroup>
    <subgroup>tts_bit_not_equal</subgroup>
    <subgroup>tts_constexpr_equal</subgroup>
    <subgroup>tts_constexpr_greater</subgroup>
    <subgroup>tts_constexpr_greater_equal</subgroup>
    <subgroup>tts_constexpr_less</subgroup>
    <subgroup>tts_constexpr_less_equal</subgroup>
    <subgroup>tts_constexpr_not_equal</subgroup>
    <subgroup>tts_equal</subgroup>
    <subgroup>tts_greater</subgroup>
    <subgroup>tts_greater_equal</subgroup>
    <subgroup>tts_less</subgroup>
    <subgroup>tts_less_equal</subgroup>
    <subgroup>tts_not_equal</subgroup>
    <subgroup>tts_typed_equal</subgroup>
    <subgroup>tts_typed_greater</subgroup>
    <subgroup>tts_typed_greater_equal</subgroup>
    <subgroup>tts_typed_less</subgroup>
    <subgroup>tts_typed_less_equal</subgroup>
    <subgroup>tts_typed_not_equal</subgroup>
  </compound>
  <compound kind="group">
    <name>test-sequence</name>
    <title>Sequence Tests Macros</title>
    <filename>group__test-sequence.html</filename>
    <subgroup>tts_all_absolute_equal</subgroup>
    <subgroup>tts_all_equal</subgroup>
    <subgroup>tts_all_ieee_equal</subgroup>
    <subgroup>tts_all_relative_equal</subgroup>
    <subgroup>tts_all_ulp_equal</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_absolute_equal</name>
    <title>TTS_ABSOLUTE_EQUAL</title>
    <filename>group__tts__absolute__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ABSOLUTE_EQUAL</name>
      <anchorfile>group__tts__absolute__equal.html</anchorfile>
      <anchor>gaf540e2316ab84407390f0b62febfffd1</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_absolute_equal</name>
    <title>TTS_ALL_ABSOLUTE_EQUAL</title>
    <filename>group__tts__all__absolute__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_ABSOLUTE_EQUAL</name>
      <anchorfile>group__tts__all__absolute__equal.html</anchorfile>
      <anchor>gad825e0df73e1fb1669837cdbd8f4ba40</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_equal</name>
    <title>TTS_ALL_EQUAL</title>
    <filename>group__tts__all__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_EQUAL</name>
      <anchorfile>group__tts__all__equal.html</anchorfile>
      <anchor>ga5a93eb80d6f11fdddb2b00616e8c33b7</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_ieee_equal</name>
    <title>TTS_ALL_IEEE_EQUAL</title>
    <filename>group__tts__all__ieee__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_IEEE_EQUAL</name>
      <anchorfile>group__tts__all__ieee__equal.html</anchorfile>
      <anchor>gaa8195215a7938bde4219b81dbc772a92</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_relative_equal</name>
    <title>TTS_ALL_RELATIVE_EQUAL</title>
    <filename>group__tts__all__relative__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_RELATIVE_EQUAL</name>
      <anchorfile>group__tts__all__relative__equal.html</anchorfile>
      <anchor>gaac398cee8b7655a7e49ed6047d7c233b</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_all_ulp_equal</name>
    <title>TTS_ALL_ULP_EQUAL</title>
    <filename>group__tts__all__ulp__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ALL_ULP_EQUAL</name>
      <anchorfile>group__tts__all__ulp__equal.html</anchorfile>
      <anchor>gab7e461674c9066bbd4c333e50595ab09</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_and_then</name>
    <title>TTS_AND_THEN</title>
    <filename>group__tts__and__then.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_AND_THEN</name>
      <anchorfile>group__tts__and__then.html</anchorfile>
      <anchor>ga36226295afb27d17e36249a61a3864af</anchor>
      <arglist>(MESSAGE)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bit_equal</name>
    <title>TTS_BIT_EQUAL</title>
    <filename>group__tts__bit__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_BIT_EQUAL</name>
      <anchorfile>group__tts__bit__equal.html</anchorfile>
      <anchor>ga7e22dd58cf97c15c43af306d4a851717</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bit_not_equal</name>
    <title>TTS_BIT_NOT_EQUAL</title>
    <filename>group__tts__bit__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_BIT_NOT_EQUAL</name>
      <anchorfile>group__tts__bit__not__equal.html</anchorfile>
      <anchor>ga077362a50ea4b83fe31f75f6c560cfea</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case</name>
    <title>TTS_CASE</title>
    <filename>group__tts__case.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE</name>
      <anchorfile>group__tts__case.html</anchorfile>
      <anchor>ga8f02c0809d6d7acc4b7eadd9d269cdc5</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_in</name>
    <title>TTS_CASE_IN</title>
    <filename>group__tts__case__in.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_IN</name>
      <anchorfile>group__tts__case__in.html</anchorfile>
      <anchor>gafb43727306d05936445bdbfc19271faf</anchor>
      <arglist>(ID,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_tpl</name>
    <title>TTS_CASE_TPL</title>
    <filename>group__tts__case__tpl.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_TPL</name>
      <anchorfile>group__tts__case__tpl.html</anchorfile>
      <anchor>ga00d91e3b8e2f57672cd95ee48992c707</anchor>
      <arglist>(ID,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_tpl_in</name>
    <title>TTS_CASE_TPL_IN</title>
    <filename>group__tts__case__tpl__in.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_TPL_IN</name>
      <anchorfile>group__tts__case__tpl__in.html</anchorfile>
      <anchor>ga0ae70a27320c95cf79dded90b1bfe335</anchor>
      <arglist>(ID, TYPES,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_case_with</name>
    <title>TTS_CASE_WITH</title>
    <filename>group__tts__case__with.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CASE_WITH</name>
      <anchorfile>group__tts__case__with.html</anchorfile>
      <anchor>ga0a60c7376c3894c5d3b7c5be8201478f</anchor>
      <arglist>(ID, TYPES,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_consteval</name>
    <title>TTS_CONSTEVAL</title>
    <filename>group__tts__consteval.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEVAL</name>
      <anchorfile>group__tts__consteval.html</anchorfile>
      <anchor>ga56836491fb49db2f46b28859756efc7c</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr</name>
    <title>TTS_CONSTEXPR</title>
    <filename>group__tts__constexpr.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR</name>
      <anchorfile>group__tts__constexpr.html</anchorfile>
      <anchor>ga42099927b0ce397c53f0faf21f702a20</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_equal</name>
    <title>TTS_CONSTEXPR_EQUAL</title>
    <filename>group__tts__constexpr__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EQUAL</name>
      <anchorfile>group__tts__constexpr__equal.html</anchorfile>
      <anchor>ga8cef7c5be110750a5fccf13db94a913c</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_expect</name>
    <title>TTS_CONSTEXPR_EXPECT</title>
    <filename>group__tts__constexpr__expect.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EXPECT</name>
      <anchorfile>group__tts__constexpr__expect.html</anchorfile>
      <anchor>ga8f27b3b9b08ab6c181cacb2e79a50591</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_expect_not</name>
    <title>TTS_CONSTEXPR_EXPECT_NOT</title>
    <filename>group__tts__constexpr__expect__not.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_EXPECT_NOT</name>
      <anchorfile>group__tts__constexpr__expect__not.html</anchorfile>
      <anchor>ga09128df27805375d19d923dadc5f2daf</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_greater</name>
    <title>TTS_CONSTEXPR_GREATER</title>
    <filename>group__tts__constexpr__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_GREATER</name>
      <anchorfile>group__tts__constexpr__greater.html</anchorfile>
      <anchor>gaebbbbfae70585abf5b6be4428b2c5713</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_greater_equal</name>
    <title>TTS_CONSTEXPR_GREATER_EQUAL</title>
    <filename>group__tts__constexpr__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_GREATER_EQUAL</name>
      <anchorfile>group__tts__constexpr__greater__equal.html</anchorfile>
      <anchor>ga13898c7492c2bf9ca8b8146cc1510fea</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_less</name>
    <title>TTS_CONSTEXPR_LESS</title>
    <filename>group__tts__constexpr__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_LESS</name>
      <anchorfile>group__tts__constexpr__less.html</anchorfile>
      <anchor>gaf7d95b00a74fb828bbd60b50fb4ee18e</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_less_equal</name>
    <title>TTS_CONSTEXPR_LESS_EQUAL</title>
    <filename>group__tts__constexpr__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_LESS_EQUAL</name>
      <anchorfile>group__tts__constexpr__less__equal.html</anchorfile>
      <anchor>ga6650da0ab50af14da5642553aa9f0249</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constexpr_not_equal</name>
    <title>TTS_CONSTEXPR_NOT_EQUAL</title>
    <filename>group__tts__constexpr__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONSTEXPR_NOT_EQUAL</name>
      <anchorfile>group__tts__constexpr__not__equal.html</anchorfile>
      <anchor>ga1c05dc582ca8e663be1f0b1ce98e1d18</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_context</name>
    <title>TTS_CONTEXT</title>
    <filename>group__tts__context.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CONTEXT</name>
      <anchorfile>group__tts__context.html</anchorfile>
      <anchor>ga17983c7153185ce22470c8bd2b712485</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_custom_driver_function</name>
    <title>TTS_CUSTOM_DRIVER_FUNCTION</title>
    <filename>group__tts__custom__driver__function.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_CUSTOM_DRIVER_FUNCTION</name>
      <anchorfile>group__tts__custom__driver__function.html</anchorfile>
      <anchor>gac451ae42ba6d30988c42480129c8bb59</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_equal</name>
    <title>TTS_EQUAL</title>
    <filename>group__tts__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EQUAL</name>
      <anchorfile>group__tts__equal.html</anchorfile>
      <anchor>gafc88cdb469bdc19411c7b0e9f7f33ae1</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect</name>
    <title>TTS_EXPECT</title>
    <filename>group__tts__expect.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT</name>
      <anchorfile>group__tts__expect.html</anchorfile>
      <anchor>gac6b5f64430d5335450f45c6f7b1bbc40</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_compiles</name>
    <title>TTS_EXPECT_COMPILES</title>
    <filename>group__tts__expect__compiles.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_COMPILES</name>
      <anchorfile>group__tts__expect__compiles.html</anchorfile>
      <anchor>ga9127c128ee9f5b4d6bd3b7e7ce78b027</anchor>
      <arglist>(Symbols, Expression,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_not</name>
    <title>TTS_EXPECT_NOT</title>
    <filename>group__tts__expect__not.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_NOT</name>
      <anchorfile>group__tts__expect__not.html</anchorfile>
      <anchor>gaaa8c6daa892bf6b6c20d6f049e340567</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expect_not_compiles</name>
    <title>TTS_EXPECT_NOT_COMPILES</title>
    <filename>group__tts__expect__not__compiles.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPECT_NOT_COMPILES</name>
      <anchorfile>group__tts__expect__not__compiles.html</anchorfile>
      <anchor>ga4047df0595cb9937d9d0406581e66a2f</anchor>
      <arglist>(Symbols..., Expression,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_expr_is</name>
    <title>TTS_EXPR_IS</title>
    <filename>group__tts__expr__is.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_EXPR_IS</name>
      <anchorfile>group__tts__expr__is.html</anchorfile>
      <anchor>gaefac9e4f88dbb637d5457b45fdd7de5f</anchor>
      <arglist>(EXPR, TYPE,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_fail</name>
    <title>TTS_FAIL</title>
    <filename>group__tts__fail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_FAIL</name>
      <anchorfile>group__tts__fail.html</anchorfile>
      <anchor>gaf153bcc0d0af945474124db046b2d958</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_fatal</name>
    <title>TTS_FATAL</title>
    <filename>group__tts__fatal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_FATAL</name>
      <anchorfile>group__tts__fatal.html</anchorfile>
      <anchor>gacce7003b6dde780e39e20c3fecdc08bb</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_greater</name>
    <title>TTS_GREATER</title>
    <filename>group__tts__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_GREATER</name>
      <anchorfile>group__tts__greater.html</anchorfile>
      <anchor>gafdc655f9fc11b2894b5be4748b3b4cf2</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_greater_equal</name>
    <title>TTS_GREATER_EQUAL</title>
    <filename>group__tts__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_GREATER_EQUAL</name>
      <anchorfile>group__tts__greater__equal.html</anchorfile>
      <anchor>gac4de7d35f38edf73b2a602538100ea23</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ieee_equal</name>
    <title>TTS_IEEE_EQUAL</title>
    <filename>group__tts__ieee__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_IEEE_EQUAL</name>
      <anchorfile>group__tts__ieee__equal.html</anchorfile>
      <anchor>gaab7ac6c9754243b3103e85283cbd2952</anchor>
      <arglist>(L, R,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_less</name>
    <title>TTS_LESS</title>
    <filename>group__tts__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_LESS</name>
      <anchorfile>group__tts__less.html</anchorfile>
      <anchor>ga7682358fd38e60210da710f7d9ba6399</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_less_equal</name>
    <title>TTS_LESS_EQUAL</title>
    <filename>group__tts__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_LESS_EQUAL</name>
      <anchorfile>group__tts__less__equal.html</anchorfile>
      <anchor>ga1439009af7ca90350dfe8859bde88926</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_main</name>
    <title>TTS_MAIN</title>
    <filename>group__tts__main.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_MAIN</name>
      <anchorfile>group__tts__main.html</anchorfile>
      <anchor>ga38edfacbc423bfee9ab6bcbd24c6eef5</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_mayfail</name>
    <title>TTS_MAYFAIL</title>
    <filename>group__tts__mayfail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_MAYFAIL</name>
      <anchorfile>group__tts__mayfail.html</anchorfile>
      <anchor>ga4b8a89f672881723dbe70f50e627ebf8</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_not_equal</name>
    <title>TTS_NOT_EQUAL</title>
    <filename>group__tts__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_NOT_EQUAL</name>
      <anchorfile>group__tts__not__equal.html</anchorfile>
      <anchor>ga8345709fe68ffaec8be13a17cc001257</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_no_throw</name>
    <title>TTS_NO_THROW</title>
    <filename>group__tts__no__throw.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_NO_THROW</name>
      <anchorfile>group__tts__no__throw.html</anchorfile>
      <anchor>ga73a53c85dca47c0b593e451e30d62bec</anchor>
      <arglist>(EXPR,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_pass</name>
    <title>TTS_PASS</title>
    <filename>group__tts__pass.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_PASS</name>
      <anchorfile>group__tts__pass.html</anchorfile>
      <anchor>ga716bf0e62df7eb57ae864b0a250e445b</anchor>
      <arglist>(...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_register_benchmark</name>
    <title>TTS_REGISTER_BENCHMARK</title>
    <filename>group__tts__register__benchmark.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_REGISTER_BENCHMARK</name>
      <anchorfile>group__tts__register__benchmark.html</anchorfile>
      <anchor>gac1b56ec25a8c80a16eb03990820cb78a</anchor>
      <arglist>(RUNNER, TYPE, NAME, FUNC,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_register_sink</name>
    <title>TTS_REGISTER_SINK</title>
    <filename>group__tts__register__sink.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_REGISTER_SINK</name>
      <anchorfile>group__tts__register__sink.html</anchorfile>
      <anchor>ga3f9745024163bb654a08ddc99dbce681</anchor>
      <arglist>(NAME, TYPE,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_relative_equal</name>
    <title>TTS_RELATIVE_EQUAL</title>
    <filename>group__tts__relative__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_RELATIVE_EQUAL</name>
      <anchorfile>group__tts__relative__equal.html</anchorfile>
      <anchor>ga66fac5cd0984cf9238901308cc60df3e</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_throw</name>
    <title>TTS_THROW</title>
    <filename>group__tts__throw.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_THROW</name>
      <anchorfile>group__tts__throw.html</anchorfile>
      <anchor>ga55820a3f048b29e7e4f33d0730d072c8</anchor>
      <arglist>(EXPR, EXCEPTION,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_timeout</name>
    <title>TTS_TIMEOUT</title>
    <filename>group__tts__timeout.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TIMEOUT</name>
      <anchorfile>group__tts__timeout.html</anchorfile>
      <anchor>ga761dc95ad62ab8e7781f003c60888386</anchor>
      <arglist>(MS, ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_equal</name>
    <title>TTS_TYPED_EQUAL</title>
    <filename>group__tts__typed__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_EQUAL</name>
      <anchorfile>group__tts__typed__equal.html</anchorfile>
      <anchor>ga2fe1a944ff62f78b3d41014c7da16833</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_greater</name>
    <title>TTS_TYPED_GREATER</title>
    <filename>group__tts__typed__greater.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_GREATER</name>
      <anchorfile>group__tts__typed__greater.html</anchorfile>
      <anchor>ga6a90c373a81c24de25c21ab0de876da3</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_greater_equal</name>
    <title>TTS_TYPED_GREATER_EQUAL</title>
    <filename>group__tts__typed__greater__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_GREATER_EQUAL</name>
      <anchorfile>group__tts__typed__greater__equal.html</anchorfile>
      <anchor>ga1b3c9829da62a684ca0aebb408e88004</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_less</name>
    <title>TTS_TYPED_LESS</title>
    <filename>group__tts__typed__less.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_LESS</name>
      <anchorfile>group__tts__typed__less.html</anchorfile>
      <anchor>ga321b28dabad138008cb5781f6e0f4f85</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_less_equal</name>
    <title>TTS_TYPED_LESS_EQUAL</title>
    <filename>group__tts__typed__less__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_LESS_EQUAL</name>
      <anchorfile>group__tts__typed__less__equal.html</anchorfile>
      <anchor>gaf05aa77455a2ae962c6e00f2086d063d</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typed_not_equal</name>
    <title>TTS_TYPED_NOT_EQUAL</title>
    <filename>group__tts__typed__not__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPED_NOT_EQUAL</name>
      <anchorfile>group__tts__typed__not__equal.html</anchorfile>
      <anchor>gab49da0ae0de2c26fc284f41bf04557d4</anchor>
      <arglist>(LHS, RHS,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_type_is</name>
    <title>TTS_TYPE_IS</title>
    <filename>group__tts__type__is.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_TYPE_IS</name>
      <anchorfile>group__tts__type__is.html</anchorfile>
      <anchor>gae409fedd6a2e86ff8cc2f9c832dcff3f</anchor>
      <arglist>(TYPE, REF,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_equal</name>
    <title>TTS_ULP_EQUAL</title>
    <filename>group__tts__ulp__equal.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ULP_EQUAL</name>
      <anchorfile>group__tts__ulp__equal.html</anchorfile>
      <anchor>ga5813c6197c7af5b0ed77d88ce63592a1</anchor>
      <arglist>(L, R, N,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_range_check</name>
    <title>TTS_ULP_RANGE_CHECK</title>
    <filename>group__tts__ulp__range__check.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_ULP_RANGE_CHECK</name>
      <anchorfile>group__tts__ulp__range__check.html</anchorfile>
      <anchor>gaa839a99324a6f4a03c536a433d30d2b9</anchor>
      <arglist>(Producer, RefType, NewType, RefFunc, NewFunc,...)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_when</name>
    <title>TTS_WHEN</title>
    <filename>group__tts__when.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_WHEN</name>
      <anchorfile>group__tts__when.html</anchorfile>
      <anchor>ga70b895c13fd5ab455fb7c46226fdc6b3</anchor>
      <arglist>(STORY)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_xfail</name>
    <title>TTS_XFAIL</title>
    <filename>group__tts__xfail.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_XFAIL</name>
      <anchorfile>group__tts__xfail.html</anchorfile>
      <anchor>gad72988c12f401bb1eb13a4f6788f1d10</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_xinvalid</name>
    <title>TTS_XINVALID</title>
    <filename>group__tts__xinvalid.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>TTS_XINVALID</name>
      <anchorfile>group__tts__xinvalid.html</anchorfile>
      <anchor>gaf1c68a2be4317b8c67da12e50e997406</anchor>
      <arglist>(ID)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>test-scenario</name>
    <title>Tests definition macros</title>
    <filename>group__test-scenario.html</filename>
    <subgroup>tts_and_then</subgroup>
    <subgroup>tts_case</subgroup>
    <subgroup>tts_case_in</subgroup>
    <subgroup>tts_case_tpl</subgroup>
    <subgroup>tts_case_tpl_in</subgroup>
    <subgroup>tts_case_with</subgroup>
    <subgroup>tts_consteval</subgroup>
    <subgroup>tts_constexpr</subgroup>
    <subgroup>tts_context</subgroup>
    <subgroup>tts_mayfail</subgroup>
    <subgroup>tts_timeout</subgroup>
    <subgroup>tts_when</subgroup>
    <subgroup>tts_xfail</subgroup>
    <subgroup>tts_xinvalid</subgroup>
    <subgroup>tts_constant</subgroup>
    <subgroup>tts_runtime</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-text</name>
    <title>Text Utilities</title>
    <filename>group__tools-text.html</filename>
    <subgroup>tts_as_text</subgroup>
    <class kind="struct">tts::display</class>
    <class kind="struct">tts::text</class>
  </compound>
  <compound kind="group">
    <name>test-types</name>
    <title>Type Tests Macros</title>
    <filename>group__test-types.html</filename>
    <subgroup>tts_expect_compiles</subgroup>
    <subgroup>tts_expect_not_compiles</subgroup>
    <subgroup>tts_expr_is</subgroup>
    <subgroup>tts_type_is</subgroup>
  </compound>
  <compound kind="group">
    <name>tools-types</name>
    <title>Type Utilities</title>
    <filename>group__tools-types.html</filename>
    <subgroup>tts_arithmetic_types</subgroup>
    <subgroup>tts_int_types</subgroup>
    <subgroup>tts_integral_types</subgroup>
    <subgroup>tts_name</subgroup>
    <subgroup>tts_real_types</subgroup>
    <subgroup>tts_signed_types</subgroup>
    <subgroup>tts_typename_</subgroup>
    <subgroup>tts_uint_types</subgroup>
    <class kind="struct">tts::cartesian_product</class>
    <class kind="struct">tts::filter</class>
    <class kind="struct">tts::type</class>
    <class kind="struct">tts::types</class>
  </compound>
  <compound kind="group">
    <name>tools-random</name>
    <title>Utilities</title>
    <filename>group__tools-random.html</filename>
    <subgroup>tts_random_seed</subgroup>
    <subgroup>tts_random_value</subgroup>
    <subgroup>tts_set_random_seed</subgroup>
  </compound>
  <compound kind="group">
    <name>tts_absolute_check</name>
    <title>tts::absolute_check</title>
    <filename>group__tts__absolute__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::absolute_check</name>
      <anchorfile>group__tts__absolute__check.html</anchorfile>
      <anchor>ga839002675e78cc93d0c421beeb976014</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_arguments</name>
    <title>tts::arguments</title>
    <filename>group__tts__arguments.html</filename>
    <member kind="function">
      <type>options const &amp;</type>
      <name>tts::arguments</name>
      <anchorfile>group__tts__arguments.html</anchorfile>
      <anchor>ga1e9e78ed104b86ad669dbb9bc9471343</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_arithmetic_types</name>
    <title>tts::arithmetic_types</title>
    <filename>group__tts__arithmetic__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float, std::int64_t, std::int32_t, std::int16_t, std::int8_t, std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::arithmetic_types</name>
      <anchorfile>group__tts__arithmetic__types.html</anchorfile>
      <anchor>ga61be1d2d747e57cd85b8317dea1efcc6</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_as_text</name>
    <title>tts::as_text</title>
    <filename>group__tts__as__text.html</filename>
    <member kind="function">
      <type>text</type>
      <name>tts::as_text</name>
      <anchorfile>group__tts__as__text.html</anchorfile>
      <anchor>ga044124276e1b1e518a746121e16b0fad</anchor>
      <arglist>(T const &amp;e)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_benchmark</name>
    <title>tts::bench::benchmark</title>
    <filename>group__tts__bench__benchmark.html</filename>
    <member kind="typedef">
      <type>basic_benchmark&lt; default_traits &gt;</type>
      <name>tts::bench::benchmark</name>
      <anchorfile>group__tts__bench__benchmark.html</anchorfile>
      <anchor>ga9354096a29a7a10b11313c0909d7c6f7</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_convert</name>
    <title>tts::bench::convert</title>
    <filename>group__tts__bench__convert.html</filename>
    <member kind="function">
      <type>tts::buffer&lt; U &gt;</type>
      <name>tts::bench::convert</name>
      <anchorfile>group__tts__bench__convert.html</anchorfile>
      <anchor>ga6bd29909445d2570ef4aeafae1904be1</anchor>
      <arglist>(tts::buffer&lt; T &gt; const &amp;values)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_random</name>
    <title>tts::bench::random</title>
    <filename>group__tts__bench__random.html</filename>
    <member kind="function">
      <type>tts::buffer&lt; T &gt;</type>
      <name>tts::bench::random</name>
      <anchorfile>group__tts__bench__random.html</anchorfile>
      <anchor>gacfdd21eaeccbe765f1c5465878daf008</anchor>
      <arglist>(T mini, T maxi, std::size_t count=size)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_roll</name>
    <title>tts::bench::roll</title>
    <filename>group__tts__bench__roll.html</filename>
    <member kind="function">
      <type>T</type>
      <name>tts::bench::roll</name>
      <anchorfile>group__tts__bench__roll.html</anchorfile>
      <anchor>ga79d704ad1bb1c41a0c79af2442e6e4ba</anchor>
      <arglist>(T mini, T maxi)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_bench_size</name>
    <title>tts::bench::size</title>
    <filename>group__tts__bench__size.html</filename>
    <member kind="variable">
      <type>constexpr std::size_t</type>
      <name>tts::bench::size</name>
      <anchorfile>group__tts__bench__size.html</anchorfile>
      <anchor>ga0370e31b901f7088ba56ba7576392afc</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_constant</name>
    <title>tts::constant</title>
    <filename>group__tts__constant.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::constant</name>
      <anchorfile>group__tts__constant.html</anchorfile>
      <anchor>ga3d74a197bd657f33f78ed7ab4ed6d25f</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_convert_as</name>
    <title>tts::convert_as</title>
    <filename>group__tts__convert__as.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::convert_as</name>
      <anchorfile>group__tts__convert__as.html</anchorfile>
      <anchor>gaab0ecf513cd7c017ecbb918bcf60f091</anchor>
      <arglist>(V const &amp;v, type&lt; T &gt; const &amp;)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_counter</name>
    <title>tts::counter</title>
    <filename>group__tts__counter.html</filename>
    <member kind="typedef">
      <type>unsigned long long</type>
      <name>tts::counter</name>
      <anchorfile>group__tts__counter.html</anchorfile>
      <anchor>ga80b0564d32e18e5410eb9b391f04dffd</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ieee_check</name>
    <title>tts::ieee_check</title>
    <filename>group__tts__ieee__check.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::ieee_check</name>
      <anchorfile>group__tts__ieee__check.html</anchorfile>
      <anchor>ga5ad6651e0bf21e28acd2103d87d37ec3</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_initialize</name>
    <title>tts::initialize</title>
    <filename>group__tts__initialize.html</filename>
    <member kind="function">
      <type>void</type>
      <name>tts::initialize</name>
      <anchorfile>group__tts__initialize.html</anchorfile>
      <anchor>ga8b25d232b7bc19668349b1defdc1e7f9</anchor>
      <arglist>(int argc, char const **argv)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_int_types</name>
    <title>tts::int_types</title>
    <filename>group__tts__int__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::int64_t, std::int32_t, std::int16_t, std::int8_t &gt;</type>
      <name>tts::int_types</name>
      <anchorfile>group__tts__int__types.html</anchorfile>
      <anchor>gadc998a2d00a61bdc9de24e8631429bfe</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_integral_types</name>
    <title>tts::integral_types</title>
    <filename>group__tts__integral__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::int64_t, std::int32_t, std::int16_t, std::int8_t, std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::integral_types</name>
      <anchorfile>group__tts__integral__types.html</anchorfile>
      <anchor>ga508d14441e28f0181a9925440f955837</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_detailed</name>
    <title>tts::is_detailed</title>
    <filename>group__tts__is__detailed.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_detailed</name>
      <anchorfile>group__tts__is__detailed.html</anchorfile>
      <anchor>ga62a3ebe910e7837385bce5f304a1a887</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_quiet</name>
    <title>tts::is_quiet</title>
    <filename>group__tts__is__quiet.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_quiet</name>
      <anchorfile>group__tts__is__quiet.html</anchorfile>
      <anchor>ga922a003493831d59784364d170f0c57d</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_randoms_v</name>
    <title>tts::is_randoms_v</title>
    <filename>group__tts__is__randoms__v.html</filename>
    <member kind="variable">
      <type>constexpr bool</type>
      <name>tts::is_randoms_v</name>
      <anchorfile>group__tts__is__randoms__v.html</anchorfile>
      <anchor>ga2043fb2d208c08ab1c7ff87b895f4abf</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_is_verbose</name>
    <title>tts::is_verbose</title>
    <filename>group__tts__is__verbose.html</filename>
    <member kind="function">
      <type>bool</type>
      <name>tts::is_verbose</name>
      <anchorfile>group__tts__is__verbose.html</anchorfile>
      <anchor>ga111c01e89ab08e5cbdce117148636b27</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_limits</name>
    <title>tts::limits</title>
    <filename>group__tts__limits.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::limits_set::limits</name>
      <anchorfile>group__tts__limits.html</anchorfile>
      <anchor>ga5bdd075a33a6dcabef5e5d7e33299727</anchor>
      <arglist>(tts::type&lt; T &gt;)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_name</name>
    <title>tts::name</title>
    <filename>group__tts__name.html</filename>
    <member kind="function">
      <type>constexpr auto</type>
      <name>tts::name</name>
      <anchorfile>group__tts__name.html</anchorfile>
      <anchor>ga4a803fd6715f8e58dd6ae617651bab88</anchor>
      <arglist>(T const &amp;t)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_nanoseconds</name>
    <title>tts::nanoseconds</title>
    <filename>group__tts__nanoseconds.html</filename>
    <member kind="typedef">
      <type>unsigned long long</type>
      <name>tts::nanoseconds</name>
      <anchorfile>group__tts__nanoseconds.html</anchorfile>
      <anchor>ga4ce2d7ef3de92d4d59a3aa942896c884</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_outcome</name>
    <title>tts::outcome</title>
    <filename>group__tts__outcome.html</filename>
    <member kind="enumeration">
      <type></type>
      <name>tts::outcome</name>
      <anchorfile>group__tts__outcome.html</anchorfile>
      <anchor>gaa00ed0d043ef3899719ef14750d8a7b5</anchor>
      <arglist></arglist>
      <enumvalue file="group__tts__outcome.html" anchor="ggaa00ed0d043ef3899719ef14750d8a7b5a260ca9dd8a4577fc00b7bd5810298076">success</enumvalue>
      <enumvalue file="group__tts__outcome.html" anchor="ggaa00ed0d043ef3899719ef14750d8a7b5a3ee28fe1a60c95b89d29317f122c7021">failure</enumvalue>
      <enumvalue file="group__tts__outcome.html" anchor="ggaa00ed0d043ef3899719ef14750d8a7b5afedb2d84cafe20862cb4399751a8a7e3">invalid</enumvalue>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_output</name>
    <title>tts::output</title>
    <filename>group__tts__output.html</filename>
    <member kind="function">
      <type>output_handler &amp;</type>
      <name>tts::output</name>
      <anchorfile>group__tts__output.html</anchorfile>
      <anchor>gab7cd9133e9d54bc84a3f33ca93f3ba45</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_produce</name>
    <title>tts::produce</title>
    <filename>group__tts__produce.html</filename>
    <member kind="function">
      <type>auto</type>
      <name>tts::produce</name>
      <anchorfile>group__tts__produce.html</anchorfile>
      <anchor>ga932f1a56fbe54c1347f9e4c8331dee49</anchor>
      <arglist>(type&lt; T &gt; const &amp;t, auto g, auto... others)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_random_seed</name>
    <title>tts::random_seed</title>
    <filename>group__tts__random__seed.html</filename>
    <member kind="function">
      <type>int</type>
      <name>tts::random_seed</name>
      <anchorfile>group__tts__random__seed.html</anchorfile>
      <anchor>ga8ea524699884c8186b2ff61af741abca</anchor>
      <arglist>(int base_seed=-1)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_random_value</name>
    <title>tts::random_value</title>
    <filename>group__tts__random__value.html</filename>
    <member kind="function">
      <type>T</type>
      <name>tts::random_value</name>
      <anchorfile>group__tts__random__value.html</anchorfile>
      <anchor>ga9dc5772b5c94d78eb16251df77ce161f</anchor>
      <arglist>(T mini, T maxi)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_real_types</name>
    <title>tts::real_types</title>
    <filename>group__tts__real__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float &gt;</type>
      <name>tts::real_types</name>
      <anchorfile>group__tts__real__types.html</anchorfile>
      <anchor>ga584bcaa6595ac8c0b1ca5258c9d16b15</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_relative_check</name>
    <title>tts::relative_check</title>
    <filename>group__tts__relative__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::relative_check</name>
      <anchorfile>group__tts__relative__check.html</anchorfile>
      <anchor>ga6e18df7e178a3bcd4720b26430669df1</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_report</name>
    <title>tts::report</title>
    <filename>group__tts__report.html</filename>
    <member kind="function">
      <type>int</type>
      <name>tts::report</name>
      <anchorfile>group__tts__report.html</anchorfile>
      <anchor>ga308d4804d5e8a1913628d60ec1b481bb</anchor>
      <arglist>(counter fails, counter invalids)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_runtime</name>
    <title>tts::runtime</title>
    <filename>group__tts__runtime.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::runtime</name>
      <anchorfile>group__tts__runtime.html</anchorfile>
      <anchor>gaeab789e76bc924d4181b88c6801aaeea</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_sample</name>
    <title>tts::sample</title>
    <filename>group__tts__sample.html</filename>
    <member kind="function">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sample</name>
      <anchorfile>group__tts__sample.html</anchorfile>
      <anchor>ga4d2960bcca5eaa196236495053fd6807</anchor>
      <arglist>(std::uint64_t n)</arglist>
    </member>
    <member kind="function">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sample</name>
      <anchorfile>group__tts__sample.html</anchorfile>
      <anchor>ga0e669cfe57deb0b379204ee6146d42c3</anchor>
      <arglist>(T lo, T hi, std::uint64_t n)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_set_abort_handler</name>
    <title>tts::set_abort_handler</title>
    <filename>group__tts__set__abort__handler.html</filename>
    <member kind="function">
      <type>tts_implementation_defined</type>
      <name>tts::set_abort_handler</name>
      <anchorfile>group__tts__set__abort__handler.html</anchorfile>
      <anchor>ga111b130256e38312cb4705dccee9d4d8</anchor>
      <arglist>(Handler h)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_set_random_seed</name>
    <title>tts::set_random_seed</title>
    <filename>group__tts__set__random__seed.html</filename>
    <member kind="function">
      <type>void</type>
      <name>tts::set_random_seed</name>
      <anchorfile>group__tts__set__random__seed.html</anchorfile>
      <anchor>gab46b37834a81a463a45c3065688f6479</anchor>
      <arglist>(std::uint64_t seed)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_signed_types</name>
    <title>tts::signed_types</title>
    <filename>group__tts__signed__types.html</filename>
    <member kind="typedef">
      <type>types&lt; double, float, std::int64_t, std::int32_t, std::int16_t, std::int8_t &gt;</type>
      <name>tts::signed_types</name>
      <anchorfile>group__tts__signed__types.html</anchorfile>
      <anchor>ga82e948f13d728b23b380fc8c9201ace1</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_sweep</name>
    <title>tts::sweep</title>
    <filename>group__tts__sweep.html</filename>
    <member kind="variable">
      <type>constexpr tts_implementation_defined</type>
      <name>tts::sweep</name>
      <anchorfile>group__tts__sweep.html</anchorfile>
      <anchor>gae7f38f5eb16072431b9eea5e49ecfb4d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_typename_</name>
    <title>tts::typename_</title>
    <filename>group__tts__typename__.html</filename>
    <member kind="variable">
      <type>auto constexpr</type>
      <name>tts::typename_</name>
      <anchorfile>group__tts__typename__.html</anchorfile>
      <anchor>ga812107840eb150e332662cedfb176c10</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_uint_types</name>
    <title>tts::uint_types</title>
    <filename>group__tts__uint__types.html</filename>
    <member kind="typedef">
      <type>types&lt; std::uint64_t, std::uint32_t, std::uint16_t, std::uint8_t &gt;</type>
      <name>tts::uint_types</name>
      <anchorfile>group__tts__uint__types.html</anchorfile>
      <anchor>ga4412c8ffabd206e559eda4f1ebdd4996</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>tts_ulp_check</name>
    <title>tts::ulp_check</title>
    <filename>group__tts__ulp__check.html</filename>
    <member kind="function">
      <type>double</type>
      <name>tts::ulp_check</name>
      <anchorfile>group__tts__ulp__check.html</anchorfile>
      <anchor>ga70797fbc9070b0329ea2ea75fc42d5bf</anchor>
      <arglist>(T const &amp;a, U const &amp;b)</arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>benchmarking-design</name>
    <title>Designing a Benchmark</title>
    <filename>benchmarking-design.html</filename>
    <docanchor file="benchmarking-design.html" title="Measurement">benchmarking-design-measurement</docanchor>
    <docanchor file="benchmarking-design.html" title="Epoch, warmup, and repetition counts">benchmarking-design-counts</docanchor>
    <docanchor file="benchmarking-design.html" title="Input data">benchmarking-design-inputs</docanchor>
    <docanchor file="benchmarking-design.html" title="Functions">benchmarking-design-functions</docanchor>
    <docanchor file="benchmarking-design.html" title="Baseline">benchmarking-design-baseline</docanchor>
    <docanchor file="benchmarking-design.html" title="Types">benchmarking-design-types</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking-results</name>
    <title>Reading the Results</title>
    <filename>benchmarking-results.html</filename>
    <docanchor file="benchmarking-results.html" title="Timings">benchmarking-results-timings</docanchor>
    <docanchor file="benchmarking-results.html" title="Time per element">benchmarking-results-time</docanchor>
    <docanchor file="benchmarking-results.html" title="Speedup">benchmarking-results-speedup</docanchor>
    <docanchor file="benchmarking-results.html" title="Efficiency">benchmarking-results-efficiency</docanchor>
    <docanchor file="benchmarking-results.html" title="Stability">benchmarking-results-stability</docanchor>
    <docanchor file="benchmarking-results.html" title="Performance counters">benchmarking-results-counters</docanchor>
    <docanchor file="benchmarking-results.html" title="Information">benchmarking-results-information</docanchor>
    <docanchor file="benchmarking-results.html" title="Checks on measurements">benchmarking-results-measurement</docanchor>
    <docanchor file="benchmarking-results.html" title="CSV file">benchmarking-results-csv</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking-traits</name>
    <title>Custom Traits</title>
    <filename>benchmarking-traits.html</filename>
    <docanchor file="benchmarking-traits.html" title="Input">benchmarking-traits-input</docanchor>
    <docanchor file="benchmarking-traits.html" title="Environment">benchmarking-traits-environment</docanchor>
    <docanchor file="benchmarking-traits.html" title="Batch">benchmarking-traits-batch</docanchor>
    <docanchor file="benchmarking-traits.html" title="Throughput">benchmarking-traits-throughput</docanchor>
  </compound>
  <compound kind="page">
    <name>benchmarking</name>
    <title>First Benchmark</title>
    <filename>benchmarking.html</filename>
    <docanchor file="benchmarking.html" title="Input data">benchmarking-inputs</docanchor>
    <docanchor file="benchmarking.html" title="Functions">benchmarking-functions</docanchor>
    <docanchor file="benchmarking.html" title="Benchmark">benchmarking-benchmark</docanchor>
    <docanchor file="benchmarking.html" title="Test case">benchmarking-case</docanchor>
    <docanchor file="benchmarking.html" title="Build">benchmarking-build</docanchor>
    <docanchor file="benchmarking.html" title="Output">benchmarking-output</docanchor>
  </compound>
  <compound kind="page">
    <name>changelog</name>
    <title>Change Log</title>
    <filename>changelog.html</filename>
    <docanchor file="changelog.html" title="/__w/tts/tts/doc/changelog.md">md__2____w_2tts_2tts_2doc_2changelog</docanchor>
  </compound>
  <compound kind="page">
    <name>cli</name>
    <title>Command Line Interface</title>
    <filename>cli.html</filename>
  </compound>
  <compound kind="page">
    <name>compile-time</name>
    <title>Compile-Time Cost</title>
    <filename>compile-time.html</filename>
    <docanchor file="compile-time.html" title="Standard headers in TTS">compile-time-headers</docanchor>
    <docanchor file="compile-time.html" title="Objectives">compile-time-why</docanchor>
    <docanchor file="compile-time.html" title="Costly headers">compile-time-cost</docanchor>
    <docanchor file="compile-time.html" title="Acceptable headers">compile-time-fine</docanchor>
    <docanchor file="compile-time.html" title="TTS replacements">compile-time-precedent</docanchor>
    <docanchor file="compile-time.html" title="Other test libraries">compile-time-comparison</docanchor>
    <docanchor file="compile-time.html" title="Protocol">compile-time-comparison-protocol</docanchor>
    <docanchor file="compile-time.html" title="Test code">compile-time-comparison-code</docanchor>
    <docanchor file="compile-time.html" title="Include cost">compile-time-comparison-include</docanchor>
    <docanchor file="compile-time.html" title="Runner libraries">compile-time-comparison-mains</docanchor>
    <docanchor file="compile-time.html" title="Smallest executable">compile-time-comparison-one</docanchor>
    <docanchor file="compile-time.html" title="Single-file executables">compile-time-comparison-cases</docanchor>
    <docanchor file="compile-time.html" title="Marginal cost of a test">compile-time-comparison-tests</docanchor>
    <docanchor file="compile-time.html" title="Multi-file executables">compile-time-comparison-files</docanchor>
  </compound>
  <compound kind="page">
    <name>customize</name>
    <title>Customizing TTS Behavior</title>
    <filename>customize.html</filename>
    <docanchor file="customize.html" title="Test driver">customize-driver</docanchor>
    <docanchor file="customize.html" title="Crashed and stuck runs">customize-abort</docanchor>
    <docanchor file="customize.html" title="Display of values">customize-display</docanchor>
    <docanchor file="customize.html" title="Equality and ordering">customize-comparison</docanchor>
    <docanchor file="customize.html" title="Precision measures">customize-precision</docanchor>
    <docanchor file="customize.html" title="Data generators">customize-generator</docanchor>
  </compound>
  <compound kind="page">
    <name>licence</name>
    <title>Licence</title>
    <filename>licence.html</filename>
    <docanchor file="licence.html" title="/__w/tts/tts/doc/licence.md">md__2____w_2tts_2tts_2doc_2licence</docanchor>
  </compound>
  <compound kind="page">
    <name>rationale</name>
    <title>Rationale</title>
    <filename>rationale.html</filename>
    <docanchor file="rationale.html" title="Precision testing">ulp</docanchor>
    <docanchor file="rationale.html" title="Precision metric">ulp-metric</docanchor>
    <docanchor file="rationale.html" title="ULP distance">ulp-computing</docanchor>
    <docanchor file="rationale.html" title="Choice of a precision check">ulp-testing</docanchor>
  </compound>
  <compound kind="page">
    <name>tts_reference</name>
    <title>Reference Documentation</title>
    <filename>tts_reference.html</filename>
  </compound>
  <compound kind="page">
    <name>setup</name>
    <title>Setup</title>
    <filename>setup.html</filename>
    <docanchor file="setup.html" title="Requirements">setup-requirements</docanchor>
    <docanchor file="setup.html" title="Installation">setup-install</docanchor>
    <docanchor file="setup.html" title="With CPM">setup-cpm</docanchor>
    <docanchor file="setup.html" title="With FetchContent">setup-fetchcontent</docanchor>
    <docanchor file="setup.html" title="With a git clone">setup-source</docanchor>
    <docanchor file="setup.html" title="With the standalone files">setup-standalone</docanchor>
    <docanchor file="setup.html" title="Benchmark utilities">setup-benchmarks</docanchor>
    <docanchor file="setup.html" title="First program">setup-first</docanchor>
  </compound>
  <compound kind="page">
    <name>output-sinks</name>
    <title>Built-in Output Sinks</title>
    <filename>output-sinks.html</filename>
  </compound>
  <compound kind="page">
    <name>tts101</name>
    <title>Getting Started</title>
    <filename>tts101.html</filename>
    <docanchor file="tts101.html" title="Test Case">tuto-test-case</docanchor>
    <docanchor file="tts101.html" title="Build and Run">tuto-run</docanchor>
    <docanchor file="tts101.html" title="Testing Macros">tuto-macro</docanchor>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>The Tiny Test System</title>
    <filename>index.html</filename>
  </compound>
</tagfile>
